#pragma once
#include "raylib.h"
#include "Ball.h"
#include "Paddle.h"
#include "Brick.h"
#include "Config.h"
#include "Item.h"
#include <vector>

// 状态机：用枚举替代散乱的 bool
enum class GameState {
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER,
    VICTORY
};

struct Particle {
    Vector2 pos;
    Vector2 vel;
    Color color;
    float life; // 还能活多久
};

class Game {
public:
    Game();
    ~Game();
    void Run(); // 游戏主入口

private:
    void Init();   // 初始化所有游戏对象
    void Update(); // 处理物理、碰撞、状态转换
    void Draw();   // 处理所有渲染
    void Reset();  // 重置关卡
    
    std::vector<Item*> items; // 用来存放掉落中的道具
    
    // 【任务2优化】：对象池，提前建好 300 个粒子的坑位，拒绝频繁开辟内存
    Particle particlePool[300]; 

    // 成员变量
    GameState currentState;
    std::vector<Ball> balls; // 存放所有的球
    Paddle paddle;
    std::vector<Brick> bricks;
    
    int score;
    int lives;
};