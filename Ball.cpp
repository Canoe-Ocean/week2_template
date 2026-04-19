#include "Ball.h"

// 1. 构造函数里初始化它们
Ball::Ball(Vector2 pos, Vector2 sp, float r) {
    position = pos;
    speed = sp;
    radius = r;
    effectRemainingTime = 0.0f;
    speedMultiplier = 1.0f; // 默认正常速度
}

// 2. 吃道具时调用
void Ball::SlowDown(float duration) {
    effectRemainingTime = duration;
    speedMultiplier = 0.5f; // 为了让你肉眼看得明显点，我们改成 0.5 倍速！
}

// 3. 每帧更新倒计时
void Ball::Update(float dt) {
    if (effectRemainingTime > 0) {
        effectRemainingTime -= dt;
        if (effectRemainingTime <= 0) {
            speedMultiplier = 1.0f; // 时间到，恢复正常速度
        }
    }
}

// 4. 【核心】修改 Move 函数，乘上倍率！
void Ball::Move() {
    position.x += speed.x * speedMultiplier;
    position.y += speed.y * speedMultiplier;
}

void Ball::Draw() {
    DrawCircleV(position, radius, RED);
}

void Ball::BounceEdge(int screenWidth, int screenHeight) {
    // 左右边界
    if (position.x - radius <= 0 || position.x + radius >= screenWidth) {
        speed.x *= -1;
    }
    // 上边界
    if (position.y - radius <= 0) {
        speed.y *= -1;
    }
    // 下边界千万别反弹，让它掉下去，我们在 Game.cpp 里处理扣命！
}