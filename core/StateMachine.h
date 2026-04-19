#pragma once

/**
 * @enum GameState
 * @brief 游戏状态机中的所有状态
 * 
 * 状态定义：
 * - Menu:      主菜单界面，等待用户开始游戏或加载存档
 * - Running:   游戏运行中，蛇在移动，食物在出现
 * - Paused:    暂停状态，蛇停止移动，玩家可以继续或返回菜单
 * - GameOver:  游戏结束，蛇撞墙或撞身体，等待重新开始或退出
 * - Exit:      退出状态，游戏循环即将结束
 */
enum class GameState {
    Menu,
    Running,
    Paused,
    GameOver,
    Exit
};

/**
 * @brief 快速检查游戏是否处于运行状态
 * 用于Update()条件判断
 */
bool IsRunningState(GameState state);

/**
 * @brief 状态转换合法性检查
 * 
 * 状态转换图（所有允许的转换）：
 * 
 * Menu ──────────> Running
 *  ↓               ↓    ↑
 *  └─────────────> ├──> Paused
 *                  ↓
 *                GameOver ──┐
 *                    ↓      │
 *                   Menu <──┘
 *
 *  (所有状态都可以转向 Exit)
 * 
 * 合法转换规则：
 * - Menu    -> Running, Exit
 * - Running -> Paused, GameOver, Exit
 * - Paused  -> Running, Menu, Exit
 * - GameOver-> Menu, Exit
 * - Exit    -> (无转出)
 * 
 * 用途：可选的安全检查
 *   if (IsValidTransition(currentState, nextState)) {
 *       currentState = nextState;
 *   }
 */
bool IsValidTransition(GameState from, GameState to);
