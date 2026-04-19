#pragma once
#include "raylib.h"
#include "Ball.h"
#include "Paddle.h"
#include <vector> // <--- 修复 1：加上这个，电脑就认识 vector 了！

// 1. 抽象类：所有道具的“老祖宗”
class Item {
protected:
    Rectangle rect; 
    float speed;    
    bool active;    
    Color color;    
    const char* label; 

public:
    Item(float x, float y, Color c, const char* l) {
        rect = { x, y, 30, 30 }; 
        speed = 3.0f;
        active = true;
        color = c;
        label = l;
    }
    virtual ~Item() {}

    // <--- 修复 2：老祖宗这里的参数统一换成了 std::vector<Ball>&
    virtual void ApplyEffect(std::vector<Ball>& balls, Paddle& paddle, int& lives) = 0; 

    void Update() {
        if (active) rect.y += speed; 
        if (rect.y > GetScreenHeight()) active = false; 
    }

    void Draw() {
        if (active) {
            DrawRectangleRec(rect, color);
            DrawRectangleLinesEx(rect, 2.0f, WHITE); 
            DrawText(label, rect.x + 5, rect.y + 5, 20, BLACK); 
        }
    }

    Rectangle GetRect() { return rect; }
    bool IsActive() { return active; }
    void SetActive(bool state) { active = state; }
};

// 2. 具体道具 A：生命蘑菇（加一条命）
class ExtraLifeItem : public Item {
public:
    ExtraLifeItem(float x, float y) : Item(x, y, GREEN, "+1") {}
    // 注意：所有的子类也都统一改成了 std::vector<Ball>&
    void ApplyEffect(std::vector<Ball>& balls, Paddle& paddle, int& lives) override {
        lives++; 
    }
};

// 3. 具体道具 B：变长药水（挡板变长）
class LongPaddleItem : public Item {
public:
    LongPaddleItem(float x, float y) : Item(x, y, BLUE, "W") {}
    void ApplyEffect(std::vector<Ball>& balls, Paddle& paddle, int& lives) override {
        paddle.Extend(40.0f, 5.0f); 
    }
};

// 4. 新道具：多球分裂（+B）
class MultiBallItem : public Item {
public:
    MultiBallItem(float x, float y) : Item(x, y, ORANGE, "+B") {}
    void ApplyEffect(std::vector<Ball>& balls, Paddle& paddle, int& lives) override {
        int currentCount = balls.size();
        for (int i = 0; i < currentCount; i++) {
            Vector2 pos = balls[i].GetPosition();
            Vector2 spd = balls[i].GetSpeed();
            spd.x = -spd.x; 
            balls.push_back(Ball(pos, spd, balls[i].GetRadius()));
        }
    }
}; // <--- 修复 3：补上分号

// 5. 新道具：全体减速（S）
class SlowBallItem : public Item {
public:
    SlowBallItem(float x, float y) : Item(x, y, GRAY, "S") {}
    void ApplyEffect(std::vector<Ball>& balls, Paddle& paddle, int& lives) override {
        for (int i = 0; i < balls.size(); i++) {
            balls[i].SlowDown(5.0f); 
        }
    }
}; // <--- 修复 3：补上分号

// 6. 【工厂模式】
class ItemFactory {
public:
    static Item* CreateRandomItem(float x, float y) {
        int randNum = GetRandomValue(1, 4); // 改成 1到4 随机，因为现在有4种道具了
        if (randNum == 1) return new ExtraLifeItem(x, y);
        if (randNum == 2) return new LongPaddleItem(x, y);
        if (randNum == 3) return new MultiBallItem(x, y);
        return new SlowBallItem(x, y);
    }
};