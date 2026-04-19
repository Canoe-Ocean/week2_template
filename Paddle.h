#ifndef PADDLE_H
#define PADDLE_H

#include "raylib.h"

class Paddle {
private:
    Rectangle rect;
    float originalWidth;       // 记住最初的宽度
    float effectRemainingTime; // 剩余的特效时间
public:
Rectangle GetRect() const { return rect; }
    void Reset(float x, float y) { rect.x = x; rect.y = y; } // 用来重置挡板
    
    Paddle(float x, float y, float w, float h);
    void Draw();
    void MoveLeft(float speed);
    void MoveRight(float speed);
    // 新增这两个函数
    void Extend(float extraWidth, float duration); 
    void Update(float dt); // dt 是两帧之间的时间差
};

#endif