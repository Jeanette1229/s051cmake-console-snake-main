#include "systems/InputSystem.h"
#include <conio.h>

/**
 * @brief 输入处理主函数 - 实现"最新合法输入覆盖策略"
 * 
 * 流程：
 * 1. 检查输入是否存在
 * 2. 循环读取所有已缓冲的输入
 * 3. 对每个输入执行方向验证
 * 4. 只保留最后有效的方向（覆盖策略）
 * 5. 在帧末更新蛇的方向
 * 
 * 关键特性：
 * - 多输入合并：同一帧多个方向输入，只用最新的
 * - 防御机制：180度反向输入被过滤，防止自撞
 * - 高频输入限制：最多处理64个输入防止死循环
 * - 状态敏感：暂停/游戏结束时忽略方向输入
 */
void InputManager::Process(GameState& state, Snake& snake, bool& quit, bool& saveRequested, bool& loadRequested, bool& newGameRequested) {
    saveRequested = false;
    loadRequested = false;
    newGameRequested = false;

    if (!_kbhit()) {
        return;
    }

    Direction currentDirection = snake.CurrentDirection();
    Direction nextDirection = currentDirection;
    bool directionChanged = false;
    int loopCount = 0;
    const int MAX_INPUT_ITERATIONS = 64;  // 防止无限循环

    // 第一步：收集所有待处理输入
    // 最新合法输入覆盖策略的核心实现
    while (_kbhit() && loopCount < MAX_INPUT_ITERATIONS) {
        loopCount++;
        int key = _getch();
        Direction candidate = Direction::Stop;

        // 第二步：解析输入类型
        if (key == 0 || key == 224) {
            // 特殊键（箭头键）
            int arrow = _getch();
            candidate = MapArrowKey(arrow);
        } else {
            // 普通键（字母、空格等）
            switch (key) {
            case 'x':
            case 'X':
                quit = true;
                break;
            case 'p':
            case 'P':
                saveRequested = true;
                break;
            case 'l':
            case 'L':
                loadRequested = true;
                break;
            case 'n':
            case 'N':
                newGameRequested = true;
                break;
            case ' ':
                // 暂停 / 继续控制
                if (state == GameState::Running) {
                    state = GameState::Paused;
                } else if (state == GameState::Paused) {
                    state = GameState::Running;
                }
                break;
            case 'w':
            case 'W':
            case 's':
            case 'S':
            case 'a':
            case 'A':
            case 'd':
            case 'D':
                candidate = MapCharKey(key);
                break;
            case 'q':
            case 'Q':
                if (state != GameState::Running) {
                    quit = true;
                }
                break;
            case 'y':
            case 'Y':
                if (state == GameState::GameOver) {
                    newGameRequested = true;
                }
                break;
            default:
                break;  // 忽略无效输入
            }
        }

        // 第三步：应用最新覆盖策略
        // 只改变方向输入，且需要验证合法性
        if (candidate != Direction::Stop && 
            state != GameState::Paused && 
            state != GameState::GameOver) {
            // 关键检查：防止180度反向（自撞bug）
            if (!IsOpposite(currentDirection, candidate)) {
                nextDirection = candidate;  // 用最新的合法输入覆盖之前的
                directionChanged = true;
            }
            // 否则：当前方向无法改变，保持 nextDirection 不变
        }
    }

    // 第四步：在帧末原子地更新蛇的方向
    if (directionChanged) {
        snake.SetDirection(nextDirection);
        // 在菜单状态下，任何方向输入启动游戏
        if (state == GameState::Menu) {
            state = GameState::Running;
        }
    }
}

Direction InputManager::MapArrowKey(int arrowKey) {
    switch (arrowKey) {
    case 72:
        return Direction::Up;
    case 80:
        return Direction::Down;
    case 75:
        return Direction::Left;
    case 77:
        return Direction::Right;
    default:
        return Direction::Stop;
    }
}

Direction InputManager::MapCharKey(int key) {
    switch (key) {
    case 'w':
    case 'W':
        return Direction::Up;
    case 's':
    case 'S':
        return Direction::Down;
    case 'a':
    case 'A':
        return Direction::Left;
    case 'd':
    case 'D':
        return Direction::Right;
    default:
        return Direction::Stop;
    }
}

/**
 * @brief 判断候选方向是否与当前方向相反（180度）
 * 
 * 作用：防止蛇自动撞击身体的关键层防御
 * 
 * 示例：
 * - 蛇向右(→)移动，用户按LEFT(←)
 *   -> IsOpposite(RIGHT, LEFT) = true
 *   -> 忽略此输入，保持向右
 *   -> 蛇不会自撞
 * 
 * - 蛇向右(→)移动，用户按UP(↑)
 *   -> IsOpposite(RIGHT, UP) = false
 *   -> 接受此输入，改向上
 *   -> 蛇转向上方
 * 
 * 检查规则：只有这些对才算"相反"：
 * - LEFT ↔ RIGHT （左右相反）
 * - UP ↔ DOWN    （上下相反）
 * - 其他组合都允许（例如从LEFT可以转UP）
 */
bool InputManager::IsOpposite(Direction current, Direction candidate) {
    return (current == Direction::Left && candidate == Direction::Right) ||
           (current == Direction::Right && candidate == Direction::Left) ||
           (current == Direction::Up && candidate == Direction::Down) ||
           (current == Direction::Down && candidate == Direction::Up);
}
