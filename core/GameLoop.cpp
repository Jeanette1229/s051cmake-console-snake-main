#include "core/GameLoop.h"
#include <windows.h>
#include <chrono>
#include <thread>
#include <cstdlib>

GameLoop::GameLoop(int width, int height)
    : width_(width),
      height_(height),
      score_(0),
      state_(GameState::Menu),
      quit_(false),
      saveRequested_(false),
      loadRequested_(false),
      newGameRequested_(false),
      statusMessage_("Press N to start, L to load, P to save, X to quit"),
      saveFilePath_("save.txt") {
}

bool GameLoop::Initialize() {
    SetConsoleOutputCP(CP_UTF8);
    srand(static_cast<unsigned int>(time(nullptr)));
    if (!renderer_.Initialize(width_, height_)) {
        statusMessage_ = "Renderer initialization failed.";
        return false;
    }

    ResetGame();
    return true;
}

/**
 * @brief 重置游戏到初始状态
 * 调用场景：新游戏开始、从菜单重新开始
 */
void GameLoop::ResetGame() {
    snake_.Reset(width_ / 2, height_ / 2);
    snake_.SetDirection(Direction::Right);
    food_.Place(width_, height_, snake_.Body());
    score_ = 0;
    state_ = GameState::Menu;
    statusMessage_ = "Press N to start, L to load, P to save, X to quit.";
    timeSystem_.Reset();
    timeSystem_.UpdateScore(score_);
}

/**
 * @brief 第一阶段：输入采集
 * 调用InputManager处理所有待处理的输入
 * - 最新输入覆盖策略
 * - 防反向检查
 * - 命令处理（暂停、存档、菜单操作）
 */
void GameLoop::ProcessInput() {
    input_.Process(state_, snake_, quit_, saveRequested_, loadRequested_, newGameRequested_);
}

/**
 * @brief 第二阶段：游戏逻辑更新
 * 执行条件：Processing输入和Update分离
 * - 蛇移动一步
 * - 碰撞检测
 * - 食物吃掉则生长和得分
 * - 状态转换（游戏结束）
 * 
 * 执行频率：通过TimeSystem的固定时间步控制
 * - Low:    180ms/tick  (约5.6 ticks/sec)
 * - Medium: 120ms/tick  (约8.3 ticks/sec)
 * - High:   80ms/tick   (约12.5 ticks/sec)
 */
void GameLoop::Update() {
    if (state_ != GameState::Running) {
        return;
    }

    if (snake_.Move(width_, height_)) {
        if (snake_.HasSelfCollision()) {
            state_ = GameState::GameOver;
            statusMessage_ = "Game Over. Press N to restart or X to quit.";
            return;
        }

        if (snake_.Head() == food_.Position()) {
            score_ += 10;
            snake_.Grow();
            food_.Place(width_, height_, snake_.Body());
            timeSystem_.UpdateScore(score_);  // 动态难度调整
        }
    }
}

/**
 * @brief 第三阶段：屏幕渲染
 * 每帧都执行，显示：
 * - 游戏区域（蛇、食物）
 * - 分数和状态信息
 * - 菜单、暂停屏幕等UI
 */
void GameLoop::Render() {
    renderer_.Render(snake_, food_, score_, state_, statusMessage_);
}

bool GameLoop::SaveGame() {
    return saveSystem_.Save(saveFilePath_, snake_, food_, score_, snake_.CurrentDirection(), state_);
}

bool GameLoop::LoadGame() {
    Snake loadedSnake;
    Food loadedFood;
    int loadedScore = 0;
    Direction loadedDirection = Direction::Stop;
    GameState loadedState = GameState::Menu;

    if (!saveSystem_.Load(saveFilePath_, loadedSnake, loadedFood, loadedScore, loadedDirection, loadedState, width_, height_)) {
        return false;
    }

    snake_ = loadedSnake;
    food_ = loadedFood;
    score_ = loadedScore;
    state_ = loadedState;
    snake_.SetDirection(loadedDirection);
    timeSystem_.Reset();
    timeSystem_.UpdateScore(score_);
    return true;
}

void GameLoop::Run() {
    if (!Initialize()) {
        return;
    }

    timeSystem_.Reset();
    const std::chrono::milliseconds frameDelay(2);  // 极小休眠，防止CPU占用100%

    // ===== 主游戏循环 =====
    // 标准游戏循环：输入 -> 更新 -> 渲染（分离解耦）
    while (state_ != GameState::Exit) {
        // 第一阶段：输入采集
        // - ProcessInput()可以被中断而不阻塞
        // - InputSystem实现最新输入覆盖策略
        ProcessInput();

        // 状态转换处理（由输入或游戏逻辑触发）
        if (newGameRequested_) {
            ResetGame();
            newGameRequested_ = false;
        }

        if (loadRequested_) {
            if (LoadGame()) {
                statusMessage_ = "Loaded save.txt.";
            } else {
                statusMessage_ = "Load failed.";
            }
            loadRequested_ = false;
        }

        if (saveRequested_) {
            if (SaveGame()) {
                statusMessage_ = "Saved save.txt.";
            } else {
                statusMessage_ = "Save failed.";
            }
            saveRequested_ = false;
        }

        if (quit_) {
            state_ = GameState::Exit;
        }

        // 第二阶段：游戏逻辑更新（定时执行）
        // - 只在Running状态执行
        // - 使用TimeSystem的固定时间步控制
        // - 可能一帧执行多次或不执行（取决于帧率和目标更新频率）
        if (state_ == GameState::Running) {
            timeSystem_.Tick();
            // 时间累积器：可能需要多次Update来追赶（低端设备）
            // 也可能一次都不执行（高端设备快速渲染）
            while (timeSystem_.HasTick() && state_ == GameState::Running) {
                Update();
                timeSystem_.ConsumeTick();
            }
        } else {
            timeSystem_.Reset();
        }

        // 第三阶段：渲染输出（每帧都执行）
        // - 无状态约束，始终渲染当前游戏状态
        // - 可显示菜单、暂停屏幕、游戏结束屏幕等
        Render();

        if (state_ == GameState::Exit) {
            break;
        }

        // 极小休眠（2ms），防止CPU占用100%
        // 足够让OS调度其他进程，又不造成明显延迟
        std::this_thread::sleep_for(frameDelay);
    }

    renderer_.Shutdown();
}
