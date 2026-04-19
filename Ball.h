#ifndef BALL_H
#define BALL_H

#include "raylib.h"

class Ball {
private:
    Vector2 position;
    Vector2 speed;
    float radius;

    // --- 新增：减速道具专用 ---
    float effectRemainingTime; 
    float speedMultiplier; // 速度倍率（平时是 1.0，减速时是 0.7）

public:
    Vector2 GetPosition() const { return position; }
    float GetRadius() const { return radius; }
    Vector2 GetSpeed() const { return speed; } // <--- 新增：为了多球分裂时获取原速度
    void ReverseSpeedY() { speed.y *= -1; }
    void Reset(Vector2 pos, Vector2 sp) { position = pos; speed = sp; } // 用来掉球后重置
    
    Ball(Vector2 pos, Vector2 sp, float r);
    void Move();
    void Draw();
    void BounceEdge(int screenWidth, int screenHeight);
    // --- 新增：减速逻辑 ---
    void SlowDown(float duration); 
    void Update(float dt);
};

#endif