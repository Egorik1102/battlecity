#include "Game.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>

Game::Game() {
    menu = new Menu(screenWidth, screenHeight);
    soundShoot = LoadSound("assets/sounds/shoot.wav");
    soundExplosion = LoadSound("assets/sounds/explosion.wav");
    soundGameOver = LoadSound("assets/sounds/gameover.wav");
    soundPierce = LoadSound("assets/sounds/pierce.wav");
    musicMenu = LoadMusicStream("assets/sounds/menu_music.wav");
    musicGame = LoadMusicStream("assets/sounds/game_music.wav");
}

void Game::Init() {
    map = new Map();
    map->Init();
<<<<<<< HEAD

    Rectangle eagle = map->GetEagleRect();
    Vector2 startPos = { eagle.x - 80.0f, eagle.y }; 
    player = new Tank(startPos);

    spawnPoints = {
        { map->offset.x + 1  * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f, map->offset.y + 1 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f },
        { map->offset.x + 7  * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f, map->offset.y + 1 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f },
        { map->offset.x + 15 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f, map->offset.y + 1 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f },
        { map->offset.x + 23 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f, map->offset.y + 1 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f },
        { map->offset.x + 3  * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f, map->offset.y + 3 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f },
        { map->offset.x + 28 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f, map->offset.y + 3 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f }
    };

    enemies.clear();
    enemiesToSpawn = 20;
    lives = 3;
    volume = 0.5f;
}

void Game::RespawnPlayer() {
    lives--; if (soundEnabled) PlaySound(soundExplosion);
    if (lives > 0) {
        delete player;
        Rectangle eagle = map->GetEagleRect();
        Vector2 startPos = { eagle.x - 80.0f, eagle.y }; 
        player = new Tank(startPos);
    } else {
        state = GameState::GameOver;
        if (soundEnabled) PlaySound(soundGameOver);
    }
}

void Game::SpawnEnemy() {
    int startIdx = rand() % (int)spawnPoints.size();
    for (int i = 0; i < (int)spawnPoints.size(); ++i) {
        int idx = (startIdx + i) % spawnPoints.size();
        Vector2 sp = spawnPoints[idx];
        Rectangle spawnRect = { sp.x - 20, sp.y - 20, 40, 40 };
        if (map->CheckRectCollision(spawnRect)) continue;
        if (player && player->hp > 0 && CheckCollisionRecs(spawnRect, player->GetRect())) continue;
        bool occupied = false;
        for (const auto& e : enemies) {
            if (e.active && CheckCollisionRecs(spawnRect, e.GetRect())) { occupied = true; break; }
        }
        if (occupied) continue;
        enemies.push_back(Enemy(sp));
        return; 
    }
}

void Game::Restart() {
    delete player; delete map;
    player = nullptr; map = nullptr;
    bullets.clear(); enemyBullets.clear(); enemies.clear();
    Init();
}

void Game::Update(float dt) {
    UpdateMusicStream(musicMenu);
    UpdateMusicStream(musicGame);

    if (state == GameState::Menu) {
        StopMusicStream(musicGame);
        if (!IsMusicStreamPlaying(musicMenu)) PlayMusicStream(musicMenu);
        MenuAction action = menu->Update(dt);
        if (action == MenuAction::Play) { Restart(); state = GameState::Playing; }
        if (action == MenuAction::Exit) { CloseWindow(); }
        return;
    }

    if (state == GameState::Playing) {
        StopMusicStream(musicMenu);
        if (!IsMusicStreamPlaying(musicGame)) { SetMusicVolume(musicGame, volume); PlayMusicStream(musicGame); }
    }

    if (state == GameState::Paused) {
        if (IsKeyPressed(KEY_P)) state = GameState::Playing;
        if (IsKeyPressed(KEY_R)) { Restart(); state = GameState::Playing; }
        if (IsKeyPressed(KEY_M)) { state = GameState::Menu; menu->Reset(); }
        
        if (IsKeyPressed(KEY_RIGHT)) { 
            volume += 0.1f; if (volume > 1.0f) volume = 1.0f; 
            SetMusicVolume(musicGame, volume); SetSoundVolume(soundShoot, volume); SetSoundVolume(soundExplosion, volume); SetSoundVolume(soundGameOver, volume); SetSoundVolume(soundPierce, volume);
        }
        if (IsKeyPressed(KEY_LEFT)) { 
            volume -= 0.1f; if (volume < 0.0f) volume = 0.0f; 
            SetMusicVolume(musicGame, volume); SetSoundVolume(soundShoot, volume); SetSoundVolume(soundExplosion, volume); SetSoundVolume(soundGameOver, volume); SetSoundVolume(soundPierce, volume);
        }
        return;
    }
    if (state == GameState::GameOver || state == GameState::Victory) {
        if (IsKeyPressed(KEY_ENTER)) { state = GameState::Menu; menu->Reset(); }
        return;
    }

    if (state == GameState::Playing) {
        if (IsKeyPressed(KEY_P)) { state = GameState::Paused; return; }

        if (enemiesToSpawn > 0) {
            int activeEnemies = 0;
            for (const auto& e : enemies) if (e.active) activeEnemies++;
            if (activeEnemies < 4) { SpawnEnemy(); enemiesToSpawn--; }
        }

        if (player && player->hp > 0) {
            Vector2 oldPos = player->pos;
            player->Update(dt);
            if (map->CheckRectCollision(player->GetRect())) player->pos = oldPos;
            for (auto& e : enemies) {
                if (e.active && CheckCollisionRecs(player->GetRect(), e.GetRect())) { player->pos = oldPos; break; }
            }
            float minX = map->offset.x + 20.0f; float maxX = map->offset.x + map->GetWidthPx() - 20.0f;
            float minY = map->offset.y + 20.0f; float maxY = map->offset.y + map->GetHeightPx() - 20.0f;
            if (player->pos.x < minX) player->pos.x = minX; if (player->pos.x > maxX) player->pos.x = maxX;
            if (player->pos.y < minY) player->pos.y = minY; if (player->pos.y > maxY) player->pos.y = maxY;
        }

        if (player && player->hp > 0 && IsKeyPressed(KEY_SPACE) && bullets.size() < 5) {
            bullets.push_back(Bullet(player->pos, player->bodyAngle));
            if (soundEnabled) PlaySound(soundShoot);
        }

        for (auto& b : bullets) {
            b.Update(dt);
            if (b.active && map->IsSolidAt(b.pos.x, b.pos.y)) {
                int col, row; map->WorldToTile(b.pos.x, b.pos.y, col, row); map->DamageTile(col, row); b.active = false;
            }
        }

        for (auto& b : enemyBullets) {
            b.Update(dt);
            if (b.active) {
                if (map->IsSolidAt(b.pos.x, b.pos.y)) {
                    int col, row; map->WorldToTile(b.pos.x, b.pos.y, col, row); map->DamageTile(col, row); b.active = false;
                } else if (player && player->hp > 0 && CheckCollisionRecs({b.pos.x - 4, b.pos.y - 4, 8, 8}, player->GetRect())) {
                    player->TakeDamage(100); b.active = false;
                } else if (CheckCollisionRecs({b.pos.x - 4, b.pos.y - 4, 8, 8}, map->GetEagleRect())) {
                    b.active = false; state = GameState::GameOver; if (soundEnabled) PlaySound(soundGameOver);
                }
            }
        }

        for (auto& pBullet : bullets) {
            if (!pBullet.active) continue;
            for (auto& eBullet : enemyBullets) {
                if (!eBullet.active) continue;
                float dx = pBullet.pos.x - eBullet.pos.x; float dy = pBullet.pos.y - eBullet.pos.y;
                if (sqrtf(dx*dx + dy*dy) < 10.0f) { pBullet.active = false; eBullet.active = false; break; }
            }
        }

        bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](const Bullet& b) { return !b.active; }), bullets.end());
        enemyBullets.erase(std::remove_if(enemyBullets.begin(), enemyBullets.end(), [](const Bullet& b) { return !b.active; }), enemyBullets.end());

        for (auto& e : enemies) {
            if (e.active) {
                Vector2 oldEnemyPos = e.pos;
                e.Update(player->pos, dt);
                if (map->CheckRectCollision(e.GetRect())) { e.pos = oldEnemyPos; e.moveTimer = 0.0f; }
                if (player && CheckCollisionRecs(e.GetRect(), player->GetRect())) { e.pos = oldEnemyPos; e.moveTimer = 0.0f; }
                for (auto& other : enemies) {
                    if (&other == &e || !other.active) continue;
                    if (CheckCollisionRecs(e.GetRect(), other.GetRect())) { e.pos = oldEnemyPos; e.moveTimer = 0.0f; break; }
                }
                
                if (e.shootCooldown <= 0.0f) { 
                    enemyBullets.push_back(Bullet(e.pos, e.bodyAngle)); 
                    e.shootCooldown = 2.0f; 
                }

                for (auto& b : bullets) {
                    if (b.active && CheckCollisionRecs(e.GetRect(), {b.pos.x, b.pos.y, 8, 8})) {
                        e.TakeDamage(1);
                        b.active = false;
                        if (soundEnabled) {
                            PlaySound(soundExplosion);
                            if (rand() % 100 < 20) PlaySound(soundPierce);
                        }
                    }
                }
            }
        }

        if (player && player->hp <= 0) {
            RespawnPlayer();
        }

        bool allEnemiesDead = true;
        for (const auto& e : enemies) if (e.active) allEnemiesDead = false;
        if (enemiesToSpawn == 0 && allEnemiesDead) state = GameState::Victory;
    }
}

void Game::Draw() {
    ClearBackground({ 30, 30, 35, 255 });
    if (state == GameState::Menu) { menu->Draw(); return; }

    if (map) map->Draw();
    if (player && player->hp > 0) player->Draw();
    for (auto& b : bullets) b.Draw();
    for (auto& b : enemyBullets) b.Draw();
    for (auto& e : enemies) e.Draw();

    // === HUD СПРАВА (от 1280 до 1400) ===
    int hudX = 1280;
    DrawRectangle(hudX, 0, 120, screenHeight, { 40, 40, 40, 255 });
    DrawLine(hudX, 0, hudX, screenHeight, DARKGRAY);

    DrawText("ENEMIES", hudX + 20, 20, 20, LIGHTGRAY);
    int iconSize = 16;
    int iconSpacing = 20;
    for (int i = 0; i < enemiesToSpawn && i < 20; ++i) {
        int col = i / 10; // 2 колонки по 10
        int row = i % 10;
        DrawRectangle(hudX + 20 + col * 30, 50 + row * iconSpacing, iconSize, iconSize, DARKGRAY);
        DrawRectangleLines(hudX + 20 + col * 30, 50 + row * iconSpacing, iconSize, iconSize, BLACK);
    }

    DrawText("LIVES", hudX + 20, 300, 20, LIGHTGRAY);
    for (int i = 0; i < lives; ++i) {
        int hx = hudX + 30 + i * 25;
        int hy = 340;
        DrawCircle(hx, hy, 8, RED);
        DrawCircle(hx + 14, hy, 8, RED);
        DrawTriangle({ (float)hx, (float)hy + 14 }, { (float)(hx + 14), (float)hy + 14 }, { (float)(hx + 7), (float)hy + 30 }, RED);
    }

    if (state == GameState::Paused) {
        DrawRectangle(0, 0, 1280, screenHeight, { 0, 0, 0, 200 });
        DrawText("PAUSED", 640 - 80, screenHeight/2 - 100, 50, WHITE);
        DrawText("P - Resume", 640 - 70, screenHeight/2 - 30, 20, LIGHTGRAY);
        DrawText("R - Restart Level", 640 - 90, screenHeight/2, 20, LIGHTGRAY);
        DrawText("M - Main Menu", 640 - 75, screenHeight/2 + 30, 20, LIGHTGRAY);
        DrawText(TextFormat("Volume: %d%% (LEFT/RIGHT arrows)", (int)(volume * 100)), 640 - 150, screenHeight/2 + 70, 20, YELLOW);
    }
    if (state == GameState::GameOver) {
        DrawRectangle(0, 0, 1280, screenHeight, { 0, 0, 0, 200 });
        DrawText("GAME OVER", 640 - 100, screenHeight/2 - 20, 40, RED);
        DrawText("Press ENTER to return to Menu", 640 - 150, screenHeight/2 + 40, 20, WHITE);
    }
    if (state == GameState::Victory) {
        DrawRectangle(0, 0, 1280, screenHeight, { 0, 100, 0, 200 });
        DrawText("VICTORY!", 640 - 100, screenHeight/2 - 20, 50, GOLD);
        DrawText("Press ENTER to return to Menu", 640 - 150, screenHeight/2 + 40, 20, WHITE);
||||||| empty tree
=======
    Rectangle eagle = map->GetEagleRect();
    Vector2 startPos = { eagle.x - 80.0f, eagle.y }; 
    player = new Tank(startPos);

    spawnPoints = {
        { map->offset.x + 1  * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f, map->offset.y + 1 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f },
        { map->offset.x + 7  * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f, map->offset.y + 1 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f },
        { map->offset.x + 15 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f, map->offset.y + 1 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f },
        { map->offset.x + 23 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f, map->offset.y + 1 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f },
        { map->offset.x + 3  * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f, map->offset.y + 3 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f },
        { map->offset.x + 28 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f, map->offset.y + 3 * Map::TILE_SIZE + Map::TILE_SIZE / 2.0f }
    };
    enemies.clear();
    enemiesToSpawn = 20;
    lives = 3;
    volume = 0.5f;
    score = 0;
    totalKills = 0;
}

void Game::RespawnPlayer() {
    lives--;
    if (soundEnabled) PlaySound(soundExplosion);
    if (lives > 0) {
        delete player;
        Rectangle eagle = map->GetEagleRect();
        Vector2 startPos = { eagle.x - 80.0f, eagle.y }; 
        player = new Tank(startPos);
    } else {
        state = GameState::GameOver;
        if (soundEnabled) PlaySound(soundGameOver);
    }
}

void Game::SpawnEnemy() {
    int startIdx = rand() % (int)spawnPoints.size();
    for (int i = 0; i < (int)spawnPoints.size(); ++i) {
        int idx = (startIdx + i) % spawnPoints.size();
        Vector2 sp = spawnPoints[idx];
        Rectangle spawnRect = { sp.x - 20, sp.y - 20, 40, 40 };
        if (map->CheckRectCollision(spawnRect)) continue;
        if (player && player->hp > 0 && CheckCollisionRecs(spawnRect, player->GetRect())) continue;
        bool occupied = false;
        for (const auto& e : enemies) {
            if (e.active && CheckCollisionRecs(spawnRect, e.GetRect())) { occupied = true; break; }
        }
        if (occupied) continue;
        enemies.push_back(Enemy(sp));
        return; 
    }
}

void Game::Restart() {
    delete player; delete map;
    player = nullptr; map = nullptr;
    bullets.clear(); enemyBullets.clear(); enemies.clear();
    Init();
}

void Game::Update(float dt) {
    UpdateMusicStream(musicMenu);
    UpdateMusicStream(musicGame);

    if (state == GameState::Menu) {
        StopMusicStream(musicGame);
        if (!IsMusicStreamPlaying(musicMenu)) PlayMusicStream(musicMenu);
        MenuAction action = menu->Update(dt);
        if (action == MenuAction::Play) { Restart(); state = GameState::Playing; }
        if (action == MenuAction::Exit) { CloseWindow(); }
        return;
    }

    if (state == GameState::Playing) {
        StopMusicStream(musicMenu);
        if (!IsMusicStreamPlaying(musicGame)) { SetMusicVolume(musicGame, volume); PlayMusicStream(musicGame); }
    }

    if (state == GameState::Paused) {
        if (IsKeyPressed(KEY_P)) state = GameState::Playing;
        if (IsKeyPressed(KEY_R)) { Restart(); state = GameState::Playing; }
        if (IsKeyPressed(KEY_M)) { state = GameState::Menu; menu->Reset(); }
        
        if (IsKeyPressed(KEY_RIGHT)) { 
            volume += 0.1f; if (volume > 1.0f) volume = 1.0f; 
            SetMusicVolume(musicGame, volume); SetSoundVolume(soundShoot, volume); SetSoundVolume(soundExplosion, volume); SetSoundVolume(soundGameOver, volume); SetSoundVolume(soundPierce, volume);
        }
        if (IsKeyPressed(KEY_LEFT)) { 
            volume -= 0.1f; if (volume < 0.0f) volume = 0.0f; 
            SetMusicVolume(musicGame, volume); SetSoundVolume(soundShoot, volume); SetSoundVolume(soundExplosion, volume); SetSoundVolume(soundGameOver, volume); SetSoundVolume(soundPierce, volume);
        }
        return;
    }
    
    if (state == GameState::GameOver || state == GameState::Victory) {
        if (IsKeyPressed(KEY_ENTER)) { state = GameState::Menu; menu->Reset(); }
        return;
    }

    if (state == GameState::LevelClear) {
        if (IsKeyPressed(KEY_ENTER)) {
            map->NextLevel();
            enemies.clear(); enemyBullets.clear(); bullets.clear();
            enemiesToSpawn = 20;
            lives = 3;
            delete player;
            Vector2 startPos = { map->GetEagleRect().x - 80.0f, map->GetEagleRect().y };
            player = new Tank(startPos);
            state = GameState::Playing;
        }
        return;
    }

    if (state == GameState::Playing) {
        if (IsKeyPressed(KEY_P)) { state = GameState::Paused; return; }

        if (enemiesToSpawn > 0) {
            int activeEnemies = 0;
            for (const auto& e : enemies) if (e.active) activeEnemies++;
            if (activeEnemies < 4) { SpawnEnemy(); enemiesToSpawn--; }
        }

        if (player && player->hp > 0) {
            Vector2 oldPos = player->pos;
            player->Update(dt);
            if (map->CheckRectCollision(player->GetRect())) player->pos = oldPos;
            for (auto& e : enemies) {
                if (e.active && CheckCollisionRecs(player->GetRect(), e.GetRect())) { player->pos = oldPos; break; }
            }
            float minX = map->offset.x + 20.0f; float maxX = map->offset.x + map->GetWidthPx() - 20.0f;
            float minY = map->offset.y + 20.0f; float maxY = map->offset.y + map->GetHeightPx() - 20.0f;
            if (player->pos.x < minX) player->pos.x = minX; if (player->pos.x > maxX) player->pos.x = maxX;
            if (player->pos.y < minY) player->pos.y = minY; if (player->pos.y > maxY) player->pos.y = maxY;
        }

        if (player && player->hp > 0 && IsKeyPressed(KEY_SPACE) && bullets.size() < 5 && player->shootTimer >= 1.0f) {
            bullets.push_back(Bullet(player->pos, player->bodyAngle));
            player->shootTimer = 0.0f;
            if (soundEnabled) PlaySound(soundShoot);
        }

        for (auto& b : bullets) {
            b.Update(dt);
            if (b.active && map->IsSolidAt(b.pos.x, b.pos.y)) {
                int col, row; map->WorldToTile(b.pos.x, b.pos.y, col, row); map->DamageTile(col, row); b.active = false;
            }
        }

        for (auto& b : enemyBullets) {
            b.Update(dt);
            if (b.active) {
                if (map->IsSolidAt(b.pos.x, b.pos.y)) {
                    int col, row; map->WorldToTile(b.pos.x, b.pos.y, col, row); map->DamageTile(col, row); b.active = false;
                } else if (player && player->hp > 0 && CheckCollisionRecs({b.pos.x - 4, b.pos.y - 4, 8, 8}, player->GetRect())) {
                    player->TakeDamage(100); b.active = false;
                } else if (CheckCollisionRecs({b.pos.x - 4, b.pos.y - 4, 8, 8}, map->GetEagleRect())) {
                    b.active = false; state = GameState::GameOver; if (soundEnabled) PlaySound(soundGameOver);
                }
            }
        }

        for (auto& pBullet : bullets) {
            if (!pBullet.active) continue;
            for (auto& eBullet : enemyBullets) {
                if (!eBullet.active) continue;
                float dx = pBullet.pos.x - eBullet.pos.x; float dy = pBullet.pos.y - eBullet.pos.y;
                if (sqrtf(dx*dx + dy*dy) < 10.0f) { pBullet.active = false; eBullet.active = false; break; }
            }
        }

        bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](const Bullet& b) { return !b.active; }), bullets.end());
        enemyBullets.erase(std::remove_if(enemyBullets.begin(), enemyBullets.end(), [](const Bullet& b) { return !b.active; }), enemyBullets.end());

        for (auto& e : enemies) {
            if (e.active) {
                Vector2 oldEnemyPos = e.pos;
                e.Update(player->pos, dt);
                if (map->CheckRectCollision(e.GetRect())) { e.pos = oldEnemyPos; e.moveTimer = 0.0f; }
                if (player && CheckCollisionRecs(e.GetRect(), player->GetRect())) { e.pos = oldEnemyPos; e.moveTimer = 0.0f; }
                for (auto& other : enemies) {
                    if (&other == &e || !other.active) continue;
                    if (CheckCollisionRecs(e.GetRect(), other.GetRect())) { e.pos = oldEnemyPos; e.moveTimer = 0.0f; break; }
                }
                
                if (e.shootCooldown <= 0.0f) { 
                    enemyBullets.push_back(Bullet(e.pos, e.bodyAngle)); 
                    e.shootCooldown = 2.0f; 
                }

                for (auto& b : bullets) {
                    if (b.active && e.spawnTimer <= 0.0f && CheckCollisionRecs(e.GetRect(), {b.pos.x, b.pos.y, 8, 8})) {
                        e.TakeDamage(1);
                        b.active = false;
                        if (!e.active) { // Если враг убит
                            score += 100;
                            totalKills++;
                        }
                        if (soundEnabled) {
                            PlaySound(soundExplosion);
                            if (rand() % 100 < 20) PlaySound(soundPierce);
                        }
                    }
                }
            }
        }

        if (player && player->hp <= 0) RespawnPlayer();

        bool allEnemiesDead = true;
        for (const auto& e : enemies) if (e.active) allEnemiesDead = false;
        
        if (enemiesToSpawn == 0 && allEnemiesDead) {
            if (map->currentLevel < 3) {
                state = GameState::LevelClear;
            } else {
                score += lives * 200; // Бонус за жизни
                state = GameState::Victory;
            }
        }
    }
}

void Game::Draw() {
    ClearBackground({ 30, 30, 35, 255 });
    if (state == GameState::Menu) { menu->Draw(); return; }

    if (map) map->Draw();
    if (player && player->hp > 0) player->Draw();
    for (auto& b : bullets) b.Draw();
    for (auto& b : enemyBullets) b.Draw();
    for (auto& e : enemies) e.Draw();

    int hudX = 1280;
    DrawRectangle(hudX, 0, 120, screenHeight, { 40, 40, 40, 255 });
    DrawLine(hudX, 0, hudX, screenHeight, DARKGRAY);

    DrawText("ENEMIES", hudX + 20, 20, 20, LIGHTGRAY);
    int iconSize = 16;
    int iconSpacing = 20;
    for (int i = 0; i < enemiesToSpawn && i < 20; ++i) {
        int col = i / 10; int row = i % 10;
        DrawRectangle(hudX + 20 + col * 30, 50 + row * iconSpacing, iconSize, iconSize, DARKGRAY);
    }

    DrawText("LIVES", hudX + 20, 300, 20, LIGHTGRAY);
    for (int i = 0; i < lives; ++i) {
        int hx = hudX + 30 + i * 25; int hy = 340;
        DrawCircle(hx, hy, 8, RED); DrawCircle(hx + 14, hy, 8, RED);
        DrawTriangle({ (float)hx, (float)hy + 14 }, { (float)(hx + 14), (float)hy + 14 }, { (float)(hx + 7), (float)hy + 30 }, RED);
    }

    DrawText(TextFormat("SCORE: %d", score), hudX + 10, 400, 16, WHITE);
    DrawText(TextFormat("KILLS: %d", totalKills), hudX + 10, 420, 16, LIGHTGRAY);

    if (state == GameState::LevelClear) {
        DrawRectangle(0, 0, 1280, screenHeight, { 0, 0, 0, 200 });
        DrawText("LEVEL CLEAR!", 640 - 150, screenHeight/2 - 60, 50, GOLD);
        DrawText(TextFormat("Kills: %d  Score: %d", totalKills, score), 640 - 150, screenHeight/2, 30, WHITE);
        DrawText("Press ENTER to continue", 640 - 150, screenHeight/2 + 60, 20, LIGHTGRAY);
    }
    if (state == GameState::Paused) {
        DrawRectangle(0, 0, 1280, screenHeight, { 0, 0, 0, 200 });
        DrawText("PAUSED", 640 - 80, screenHeight/2 - 100, 50, WHITE);
        DrawText("P - Resume", 640 - 70, screenHeight/2 - 30, 20, LIGHTGRAY);
        DrawText("R - Restart Level", 640 - 90, screenHeight/2, 20, LIGHTGRAY);
        DrawText("M - Main Menu", 640 - 75, screenHeight/2 + 30, 20, LIGHTGRAY);
        DrawText(TextFormat("Volume: %d%% (LEFT/RIGHT arrows)", (int)(volume * 100)), 640 - 150, screenHeight/2 + 70, 20, YELLOW);
    }
    if (state == GameState::GameOver) {
        DrawRectangle(0, 0, 1280, screenHeight, { 0, 0, 0, 200 });
        DrawText("GAME OVER", 640 - 100, screenHeight/2 - 20, 40, RED);
        DrawText(TextFormat("Final Score: %d", score), 640 - 100, screenHeight/2 + 30, 30, WHITE);
        DrawText("Press ENTER to return to Menu", 640 - 150, screenHeight/2 + 70, 20, WHITE);
    }
    if (state == GameState::Victory) {
        DrawRectangle(0, 0, 1280, screenHeight, { 0, 100, 0, 200 });
        DrawText("VICTORY!", 640 - 100, screenHeight/2 - 60, 50, GOLD);
        DrawText(TextFormat("Final Score: %d", score), 640 - 100, screenHeight/2, 30, WHITE);
        DrawText("Press ENTER to return to Menu", 640 - 150, screenHeight/2 + 50, 20, WHITE);
>>>>>>> 9be83ec840dd8e307a5c0de8c36cf501d4d676b5
    }
}

void Game::Run() {
    srand((unsigned)time(nullptr));
    Init();
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        Update(dt);
        BeginDrawing(); Draw(); EndDrawing();
    }
    delete player; delete map; delete menu;
    UnloadSound(soundShoot); UnloadSound(soundExplosion); UnloadSound(soundGameOver); UnloadSound(soundPierce);
    UnloadMusicStream(musicMenu); UnloadMusicStream(musicGame);
}
