#ifndef BRICK_H
#define BRICK_H

#include "raylib.h"

class Brick {
private:
    Rectangle rect;
    bool active;
    Color color; // 新增：保存砖块自己的颜色
public:
    Rectangle GetRect() const { return rect; }

    Brick(float x, float y, float w, float h, Color c);
    void Draw();
    bool IsActive() { return active; }
    void SetActive(bool a) { active = a; }
};

#endif