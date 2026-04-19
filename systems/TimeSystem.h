#pragma once
#include <chrono>

enum class SpeedState { Low, Medium, High };

/**
 * @class TimeSystem
 * @brief 时间控制系统 - 实现固定时间步（Fixed Timestep）
 * 
 * 设计模式：时间累积器（Time Accumulator Pattern）
 * 
 * 为什么不用Sleep(100)？
 * 1. Sleep是阻塞的，会冻结整个线程
 * 2. Sleep精度低（±15ms），不可靠
 * 3. 无法在阻塞期间处理输入
 * 4. 导致游戏响应延迟
 * 
 * 时间累积器解决方案：
 * - 精确测量实际经过时间
 * - 在逻辑更新和渲染之间分离
 * - 允许高频输入不中断游戏逻辑
 * - 提供动态速度调整（基于分数）
 * 
 * 速度等级：
 * - Low:    180ms/tick  (初始，用户适应期)
 * - Medium: 120ms/tick  (得分30+，难度上升)
 * - High:   80ms/tick   (得分70+，极限挑战)
 * 
 * 核心流程（在游戏循环中）：
 *   while (running) {
 *       ProcessInput();    // 高频，无Sleep
 *       if (running) {
 *           timeSystem.Tick();
 *           while (timeSystem.HasTick()) {
 *               Update();
 *               timeSystem.ConsumeTick();
 *           }
 *       }
 *       Render();
 *       Sleep(2);  // 极小休眠防止CPU 100%
 *   }
 */
class TimeSystem {
public:
    TimeSystem();
    
    /// 重置时间系统（新游戏/加载存档时调用）
    void Reset();
    
    /// 根据得分更新速度等级（分数越高，游戏越快）
    void UpdateScore(int score);
    
    /// 更新累积器（每帧调用一次）
    void Tick();
    
    /// 检查是否应该执行游戏逻辑更新
    bool HasTick() const;
    
    /// 消费一个时间刻度（Update函数执行后调用）
    void ConsumeTick();

private:
    SpeedState speedState_;
    std::chrono::steady_clock::time_point lastTime_;
    std::chrono::milliseconds accumulator_;
    
    /// 根据当前速度等级返回每个逻辑步的时间间隔
    std::chrono::milliseconds TickInterval() const;
};
