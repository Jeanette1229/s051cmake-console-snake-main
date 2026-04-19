#include "core/StateMachine.h"

/**
 * @brief 快速检查：游戏是否正在运行
 * 
 * 在Update()中使用：
 *   if (state == GameState::Running) {
 *       timeSystem.Tick();
 *       while (timeSystem.HasTick()) {
 *           Update();  // 只在Running状态执行逻辑更新
 *       }
 *   }
 */
bool IsRunningState(GameState state) {
    return state == GameState::Running;
}

/**
 * @brief 验证状态转换的合法性
 * 
 * FSM设计原则：
 * 1. 防止非法状态转换（例如 GameOver -> Running）
 * 2. 明确状态机的拓扑结构
 * 3. 便于调试和维护
 * 
 * 架构说明：
 * - 游戏启动 -> Menu（主菜单）
 * - 用户按N或移动 -> Menu 转到 Running（开始游戏）
 * - 用户按空格 -> Running 转到 Paused（暂停）
 * - 用户按空格 -> Paused 转到 Running（恢复）
 * - 蛇碰撞 -> Running 转到 GameOver（游戏结束）
 * - 用户按N -> GameOver 转到 Menu（重新开始）
 * - 用户按X -> 任何状态 转到 Exit（退出）
 * 
 * 转换规则明细：
 * 
 * Menu （主菜单阶段）
 *   能转到: Running（开始游戏）, Exit（退出游戏）
 *   不能转到: Paused, GameOver
 *   理由：没有游戏在运行，不能暂停或结束
 * 
 * Running （游戏进行中）
 *   能转到: Paused（按空格暂停）, GameOver（碰撞结束）, Exit（按X退出）
 *   不能转到: Menu
 *   理由：游戏中不能直接回菜单（保护玩家意外操作）
 * 
 * Paused （暂停状态）
 *   能转到: Running（继续游戏）, Menu（按Q返回菜单）, Exit（按X退出）
 *   不能转到: GameOver
 *   理由：暂停时蛇不动，无法碰撞
 * 
 * GameOver （游戏结束）
 *   能转到: Menu（按N返回菜单重新开始）, Exit（按X退出）
 *   不能转到: Running, Paused
 *   理由：游戏结束需要明确的重新开始意图（按N键）
 * 
 * Exit （退出状态）
 *   不能转到任何状态（游戏循环结束）
 */
bool IsValidTransition(GameState from, GameState to) {
    // 相同状态的转换总是有效的（无操作）
    if (from == to) {
        return true;
    }

    // 根据当前状态判断可以转到哪些状态
    switch (from) {
    case GameState::Menu:
        // 菜单 -> 运行、退出
        return to == GameState::Running || to == GameState::Exit;
        
    case GameState::Running:
        // 运行中 -> 暂停、结束、退出
        return to == GameState::Paused || to == GameState::GameOver || to == GameState::Exit;
        
    case GameState::Paused:
        // 暂停 -> 继续、菜单、退出
        return to == GameState::Running || to == GameState::Menu || to == GameState::Exit;
        
    case GameState::GameOver:
        // 结束 -> 菜单、退出
        return to == GameState::Menu || to == GameState::Exit;
        
    case GameState::Exit:
        // 已退出，不能转到任何地方
        return false;
    }

    return false;
}
