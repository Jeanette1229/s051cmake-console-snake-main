#pragma once
#include <string>
#include "core/StateMachine.h"
#include "systems/TimeSystem.h"
#include "systems/InputSystem.h"
#include "systems/RenderSystem.h"
#include "gameplay/Snake.h"
#include "gameplay/Food.h"
#include "persistence/SaveSystem.h"

/**
 * @class GameLoop
 * @brief 游戏主循环类 - 实现标准的游戏引擎架构
 * 
 * 标准游戏循环的三个阶段（分离解耦）：
 * 
 * while (running) {
 *     // 第一阶段：输入采集（ProcessInput）
 *     // - 读取键盘缓冲区的所有待处理输入
 *     // - 应用最新输入覆盖策略
 *     // - 处理菜单、暂停、存档等非游戏通用命令
 *     // - 高频率（可能多次/秒）
 *     ProcessInput();
 * 
 *     // 第二阶段：状态更新（Update）
 *     // - 更新游戏逻辑（蛇移动、碰撞检测、食物生成）
 *     // - 只在游戏运行(Running)状态执行
 *     // - 使用固定时间步控制频率（通过TimeSystem）
 *     // - 约60-100Hz（取决于速度等级）
 *     if (running) {
 *         timeSystem.Tick();
 *         while (timeSystem.HasTick()) {
 *             Update();
 *             timeSystem.ConsumeTick();
 *         }
 *     }
 * 
 *     // 第三阶段：渲染输出（Render）
 *     // - 根据当前状态绘制屏幕
 *     // - 显示蛇、食物、分数、状态信息
 *     // - 跟帧率同步（通常60FPS）
 *     Render();
 * 
 *     // 超小休眠防止CPU占用100%
 *     Sleep(2);
 * }
 * 
 * 关键特性：
 * 1. 输入高频采集，逻辑定时更新，渲染每帧执行
 * 2. 无长阻塞，输入响应及时
 * 3. 逻辑与渲染分离，可独立调整
 * 4. 支持暂停、菜单导航、存档加载
 * 5. 动态难度调整（基于得分）
 */
class GameLoop {
public:
    GameLoop(int width, int height);
    
    /// 初始化游戏环境（渲染器、随机种子等）
    bool Initialize();
    
    /// 主游戏循环（直到玩家退出）
    void Run();

private:
    /// 重置游戏到初始状态（新游戏时）
    void ResetGame();
    
    /// 第一阶段：输入采集（调用InputManager）
    void ProcessInput();
    
    /// 第二阶段：逻辑更新（只在Running状态）
    void Update();
    
    /// 第三阶段：屏幕渲染（始终执行）
    void Render();
    
    /// 存档相关
    bool SaveGame();
    bool LoadGame();
    
    /// 动态调整难度
    void UpdateSpeed();

    // ===== 游戏状态 =====
    int width_;
    int height_;
    Snake snake_;
    Food food_;
    Renderer renderer_;
    InputManager input_;
    TimeSystem timeSystem_;
    SaveSystem saveSystem_;
    int score_;
    GameState state_;
    bool quit_;
    
    // ===== 命令标志 =====
    bool saveRequested_;
    bool loadRequested_;
    bool newGameRequested_;
    
    // ===== UI信息 =====
    std::string statusMessage_;
    std::string saveFilePath_;
};
