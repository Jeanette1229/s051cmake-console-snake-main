#pragma once
#include "gameplay/Snake.h"
#include "core/StateMachine.h"

/**
 * @class InputManager
 * @brief 输入系统 - 实现"最新合法输入覆盖策略"
 * 
 * 核心设计：每一帧内，允许读取多个输入，但只保留最后一个"合法方向"
 * 
 * 策略说明：
 * 1. 为什么不用队列（queue）？
 *    - 队列会积压历史输入，导致延迟感
 *    - 用户期望看到"最新"的操作响应，而非"历史"的操作执行
 *    - 例如：快速按 UP -> RIGHT，期望蛇立即右移，而非先上移再右移
 * 
 * 2. 为什么不能只取第一个输入？
 *    - 如果只取第一个输入，错过了用户最后的意图
 *    - 用户可能第一个按下错误的方向，立即纠正
 *    - 只取第一个会导致游戏不够"及时响应"
 * 
 * 3. 最新覆盖策略的优势：
 *    - 保留用户最后的合法意图
 *    - 响应流畅、贴近直觉
 *    - 避免错误输入导致自撞bug
 * 
 * @algorithm 处理流程：
 *   currentDirection = RIGHT
 *   nextDirection = RIGHT
 *   while (存在待处理输入) {
 *       input = 读取输入
 *       if (!isOpposite(input, currentDirection)) {
 *           nextDirection = input;  // 用最新的合法输入覆盖
 *       }
 *   }
 *   currentDirection = nextDirection;
 */
class InputManager {
public:
    void Process(GameState& state, Snake& snake, bool& quit, bool& saveRequested, bool& loadRequested, bool& newGameRequested);

private:
    static Direction MapArrowKey(int arrowKey);
    static Direction MapCharKey(int key);
    
    /**
     * @brief 判断两个方向是否相反（180度）
     * 
     * 防止蛇头直接撞身体的关键检查：
     * - LEFT <-> RIGHT
     * - UP <-> DOWN
     * - STOP 不检查
     */
    static bool IsOpposite(Direction current, Direction candidate);
};
