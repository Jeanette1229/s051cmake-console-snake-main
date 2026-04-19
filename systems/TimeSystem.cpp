#include "systems/TimeSystem.h"

TimeSystem::TimeSystem() {
    Reset();
}

/**
 * @brief 重置时间系统到初始状态
 * 调用场景：新游戏开始、加载存档
 */
void TimeSystem::Reset() {
    speedState_ = SpeedState::Low;
    lastTime_ = std::chrono::steady_clock::now();
    accumulator_ = std::chrono::milliseconds(0);
}

/**
 * @brief 根据得分动态调整游戏速度
 * 
 * 难度曲线：
 * - 分数 0-29:  Low    (180ms)  - 入门期，反应时间宽松
 * - 分数30-69:  Medium (120ms)  - 进阶期，难度增加33%
 * - 分数70+:    High   (80ms)   - 极限期，难度增加55%
 * 
 * 这种动态调整让玩家逐步适应难度，而非一开始就很难
 */
void TimeSystem::UpdateScore(int score) {
    if (score < 30) {
        speedState_ = SpeedState::Low;
    } else if (score < 70) {
        speedState_ = SpeedState::Medium;
    } else {
        speedState_ = SpeedState::High;
    }
}

/**
 * @brief 更新时间累积器（每一帧都调用）
 * 
 * 算法：
 * 1. 获取当前系统时间
 * 2. 计算与上次更新的时间差
 * 3. 累积到总累加器中
 * 4. 更新lastTime_为当前时间
 * 
 * 这样在下一帧的Update中就能准确通过HasTick()判断
 * 是否应该执行一个逻辑步
 */
void TimeSystem::Tick() {
    auto now = std::chrono::steady_clock::now();
    accumulator_ += std::chrono::duration_cast<std::chrono::milliseconds>(now - lastTime_);
    lastTime_ = now;
}

/**
 * @brief 检查是否存在待处理的游戏逻辑更新
 * 
 * 在游戏循环中的使用：
 * while (TimeSystem.HasTick()) {
 *     Update();           // 执行一个逻辑步
 *     ConsumeTick();      // 消费一个时间刻度
 * }
 * 
 * 这样可以处理帧率波动：
 * - 低端设备，帧率低：一帧内调用多次Update（模拟游戏逻辑追上）
 * - 高端设备，帧率高：一帧内可能不调用Update（等待时间积累）
 * - 确保游戏逻辑的更新频率与帧率解耦
 */
bool TimeSystem::HasTick() const {
    return accumulator_ >= TickInterval();
}

/**
 * @brief 消费一个逻辑时间步
 * Update()执行后马上调用，从累积器中减去一个TickInterval()
 */
void TimeSystem::ConsumeTick() {
    if (accumulator_ >= TickInterval()) {
        accumulator_ -= TickInterval();
    }
}

/**
 * @brief 根据速度状态返回单个逻辑步的时间间隔
 * 
 * 实现细节：
 * 三档速度对应三个不同的TickInterval值，
 * 越小的间隔意味着越频繁的更新，游戏越快
 */
std::chrono::milliseconds TimeSystem::TickInterval() const {
    switch (speedState_) {
    case SpeedState::Low:
        return std::chrono::milliseconds(180);
    case SpeedState::Medium:
        return std::chrono::milliseconds(120);
    case SpeedState::High:
        return std::chrono::milliseconds(80);
    default:
        return std::chrono::milliseconds(180);
    }
}
