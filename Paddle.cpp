#include "Paddle.h"

// 在构造函数里初始化它们
Paddle::Paddle(float x, float y, float w, float h) {
    rect = { x, y, w, h };
    originalWidth = w;
    effectRemainingTime = 0.0f;
}

// 吃到道具时调用
void Paddle::Extend(float extraWidth, float duration) {
    if (effectRemainingTime <= 0) { // 如果当前没有变长
        rect.width = originalWidth + extraWidth; // 变长
    }
    effectRemainingTime = duration; // 刷新持续时间（解决无限叠加的坑）
}

// 每帧更新倒计时
void Paddle::Update(float dt) {
    if (effectRemainingTime > 0) {
        effectRemainingTime -= dt; // 扣除时间
        if (effectRemainingTime <= 0) {
            rect.width = originalWidth; // 时间到了，打回原形
        }
    }
}

void Paddle::Draw() {
    DrawRectangleRec(rect, BLUE);
}

void Paddle::MoveLeft(float speed) {
    rect.x -= speed;
    if (rect.x < 0) rect.x = 0;
}

void Paddle::MoveRight(float speed) {
    rect.x += speed;
    if (rect.x + rect.width > GetScreenWidth())
        rect.x = GetScreenWidth() - rect.width;
}