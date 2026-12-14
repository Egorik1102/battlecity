#pragma once
#include "Tank.h"
#include "Bullet.h"
#include "Map.h"
#include "Menu.h"
#include "Enemy.h"
#include <vector>

enum class GameState { Menu, Playing, Paused, GameOver, Victory, LevelClear };

class Game {
public:
    Game();
    void Run();
    void Init();
    void Update(float dt);
    void Draw();
private:
    GameState state = GameState::Menu;
    Tank* player = nullptr;
    Map* map = nullptr;
    Menu* menu = nullptr;
    std::vector<Bullet> bullets;
    std::vector<Bullet> enemyBullets;
    std::vector<Enemy> enemies;
    int screenWidth = 1400;
    int screenHeight = 720;
    void Restart();

    int enemiesToSpawn = 20;
    int lives = 3;
    int score = 0;
    int totalKills = 0;
    std::vector<Vector2> spawnPoints;
    void SpawnEnemy();
    void RespawnPlayer();

    Sound soundShoot;
    Sound soundExplosion;
    Sound soundGameOver;
    Sound soundPierce;
    Music musicMenu;
    Music musicGame;
    bool soundEnabled = true;
    float volume = 0.5f;
};
