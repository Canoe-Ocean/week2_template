#include "Game.h"
#include <string>

// 1. 构造函数
Game::Game() : paddle(350, 550, 100, 20) {
}

// 析构函数：退出时清理道具内存
Game::~Game() {
    for (auto item : items) {
        delete item;
    }
    items.clear();
}

// 2. 游戏的主入口
void Game::Run() {
    InitWindow(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT, "我的打砖块游戏"); 
    SetTargetFPS(Config::FPS);

    Init(); 

    while (!WindowShouldClose()) {
        Update(); 
        Draw();   
    }

    CloseWindow(); 
}

// 3. 初始化数据
void Game::Init() {
    score = 0;
    lives = Config::START_LIVES;
    currentState = GameState::PLAYING; 

    // --- 多球模式初始化 ---
    balls.clear(); 
    balls.push_back(Ball({400, 300}, {4, -4}, 10)); 
    
    paddle.Reset(350, 550);

    // 摆放砖块
    bricks.clear(); 
    for (int row = 0; row < 5; row++) {
        Color currentRowColor = Config::ROW_COLORS[row % 5]; 
        for (int col = 0; col < 8; col++) {
            float x = 50 + col * 90;
            float y = 50 + row * 30;
            bricks.push_back(Brick(x, y, 80, 20, currentRowColor)); 
        }
    }

    // 清空上一局遗留的道具
    for (auto item : items) {
        delete item;
    }
    items.clear();
    
    // 【对象池初始化】：开局让所有粒子处于死亡状态（life = 0）
    for (int i = 0; i < 300; i++) {
        particlePool[i].life = 0.0f;
    }
}

void Game::Reset() {
    Init();
}

// 4. 核心逻辑更新
void Game::Update() {
    paddle.Update(GetFrameTime()); 

    switch (currentState) {
        
        case GameState::PLAYING: { 
            
            if (IsKeyDown(KEY_LEFT)) paddle.MoveLeft(6.0f);
            if (IsKeyDown(KEY_RIGHT)) paddle.MoveRight(6.0f);

            for (int b = balls.size() - 1; b >= 0; b--) {
                balls[b].Update(GetFrameTime()); 
                balls[b].Move();
                balls[b].BounceEdge(GetScreenWidth(), GetScreenHeight());

                if (CheckCollisionCircleRec(balls[b].GetPosition(), balls[b].GetRadius(), paddle.GetRect())) {
                    balls[b].ReverseSpeedY();
                }

                for (int i = 0; i < bricks.size(); i++) {
                    if (bricks[i].IsActive()) {
                        if (CheckCollisionCircleRec(balls[b].GetPosition(), balls[b].GetRadius(), bricks[i].GetRect())) {
                            bricks[i].SetActive(false);
                            balls[b].ReverseSpeedY();
                            score += Config::BRICK_SCORE;

                            // 【任务2优化】：从对象池里抓 10 个“死粒子”重新激活，不再用 push_back
                            int generated = 0;
                            for (int p = 0; p < 300 && generated < 10; p++) {
                                if (particlePool[p].life <= 0) { // 找到空位
                                    particlePool[p].pos = { bricks[i].GetRect().x + GetRandomValue(0, 80), bricks[i].GetRect().y + GetRandomValue(0, 20) };
                                    particlePool[p].vel = { (float)GetRandomValue(-50, 50) / 10.0f, (float)GetRandomValue(-50, 50) / 10.0f };
                                    particlePool[p].color = YELLOW;
                                    particlePool[p].life = 0.5f; // 激活！
                                    generated++;
                                }
                            }

                            if (GetRandomValue(1, 100) <= 30) {
                                items.push_back(ItemFactory::CreateRandomItem(bricks[i].GetRect().x, bricks[i].GetRect().y));
                            }
                        }
                    }
                }

                // 掉球检测
                if (balls[b].GetPosition().y - balls[b].GetRadius() > GetScreenHeight()) {
                    balls.erase(balls.begin() + b);
                }
            } 

            if (balls.empty()) {
                lives--; 
                if (lives <= 0) {
                    currentState = GameState::GAME_OVER;
                } else {
                    balls.push_back(Ball({(float)GetScreenWidth() / 2, (float)GetScreenHeight() / 2}, {4, -4}, 10));
                    paddle.Reset((float)GetScreenWidth() / 2 - 50, GetScreenHeight() - 40);
                    currentState = GameState::PAUSED;
                }
            }

            // 【任务4修复】：倒序更新道具，并带上防泄漏的 delete
            for (int i = items.size() - 1; i >= 0; i--) {
                if (items[i]->IsActive()) {
                    items[i]->Update();
                    if (CheckCollisionRecs(items[i]->GetRect(), paddle.GetRect())) {
                        items[i]->ApplyEffect(balls, paddle, lives); 
                        items[i]->SetActive(false);
                        score += 50;
                    }
                }
                
                // 核心修复：清理失效的道具，释放内存
                if (!items[i]->IsActive()) {
                    delete items[i]; 
                    items.erase(items.begin() + i); 
                }
            }

            // 【任务2优化】：更新对象池粒子，不涉及增删数组，性能拉满
            for (int i = 0; i < 300; i++) {
                if (particlePool[i].life > 0) {
                    particlePool[i].pos.x += particlePool[i].vel.x;
                    particlePool[i].pos.y += particlePool[i].vel.y;
                    particlePool[i].life -= GetFrameTime();
                }
            }

        } break; 

        case GameState::PAUSED:
            if (IsKeyPressed(KEY_SPACE)) currentState = GameState::PLAYING;
            break;

        case GameState::GAME_OVER:
            if (IsKeyPressed(KEY_ENTER)) Reset(); 
            break;

        default:
            break;
    }
}

// 5. 画出所有东西
void Game::Draw() {
    BeginDrawing();
    ClearBackground(RAYWHITE); 

    if (currentState == GameState::PLAYING || currentState == GameState::PAUSED) {
        
        paddle.Draw();

        for (int i = 0; i < balls.size(); i++) {
            balls[i].Draw();
        }

        for (int i = 0; i < bricks.size(); i++) {
            bricks[i].Draw();
        }

        for (int i = 0; i < items.size(); i++) {
            items[i]->Draw();
        }

        // 【任务2优化】：只画活着的粒子
        for (int i = 0; i < 300; i++) {
            if (particlePool[i].life > 0) {
                DrawRectangle(particlePool[i].pos.x, particlePool[i].pos.y, 4, 4, particlePool[i].color);
            }
        }

        DrawText(TextFormat("Score: %d", score), 10, 10, 20, DARKGRAY);
        DrawText(TextFormat("Lives: %d", lives), GetScreenWidth() - 100, 10, 20, DARKGRAY);

        if (currentState == GameState::PAUSED) {
            DrawText("PRESS SPACE TO PLAY", 250, 300, 20, GRAY);
        }
    }
    else if (currentState == GameState::GAME_OVER) {
        DrawText("GAME OVER", 280, 250, 40, RED);
        DrawText("PRESS ENTER TO RESTART", 240, 320, 20, DARKGRAY);
    }

    EndDrawing();
}