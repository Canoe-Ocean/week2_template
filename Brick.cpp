#include "Brick.h"

Brick::Brick(float x, float y, float w, float h, Color c) {
    rect = { x, y, w, h };
    active = true;
    color = c; // 保存传入的颜色
}

void Brick::Draw() {
    if (active) {
        DrawRectangleRec(rect, color); // 使用保存的颜色画砖块，不再是固定的 GREEN
    }
}
