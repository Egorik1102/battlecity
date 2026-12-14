#include "Enemy.h"
#include "raylib.h"
#include <cmath>
#include <cstdlib>

Enemy::Enemy(Vector2 startPos) {
    pos = startPos;
    bodyAngle = -90.0f;
    hp = 1;
    speed = 80.0f;
    active = true;
    shootCooldown = 1.5f;
    moveTimer = 0.0f;
    spawnTimer = 1.5f; 
}

void Enemy::Update(Vector2 playerPos, float dt) {
    if (!active) return;

    if (spawnTimer > 0.0f) {
        spawnTimer -= dt;
        return;
    }

    moveTimer -= dt;
    if (moveTimer <= 0.0f) {
        moveTimer = 2.0f;
        int dir = rand() % 4;
        bodyAngle = dir * 90.0f;
    }

    float radians = bodyAngle * DEG2RAD;
    Vector2 nextPos = pos;
    nextPos.x += cosf(radians) * speed * dt;
    nextPos.y += sinf(radians) * speed * dt;

    if (nextPos.x < 20 || nextPos.x > 1260 || nextPos.y < 20 || nextPos.y > 700) {
        moveTimer = 0.0f;
    } else {
        pos = nextPos;
    }

    shootCooldown -= dt;
}

void Enemy::Draw() {
    if (!active) return;

    if (spawnTimer > 0.0f) {
        float progress = 1.0f - (spawnTimer / 1.5f);
<<<<<<< HEAD
        // Простая анимация спавна (круг)
        DrawCircleV(pos, 20.0f * progress, WHITE);
        return;
    }

    // НАШ КЛАССИЧЕСКИЙ ТАНК, НО СЕРЫЙ
    Color bodyColor = { 200, 200, 200, 255 };  // Светло-серый
    Color turretColor = { 120, 120, 120, 255 }; // Темно-серый
    Color trackColor = DARKGRAY;               // Темные гусеницы

    // Гусеницы
    if (bodyAngle == 0.0f || bodyAngle == 180.0f) {
        DrawRectangle(pos.x - 20, pos.y - 22, 40, 6, trackColor);
        DrawRectangle(pos.x - 20, pos.y + 16, 40, 6, trackColor);
    } else {
        DrawRectangle(pos.x - 22, pos.y - 20, 6, 40, trackColor);
        DrawRectangle(pos.x + 16, pos.y - 20, 6, 40, trackColor);
    }

    // Корпус
    Rectangle body = { pos.x, pos.y, 36, 36 }; 
    DrawRectanglePro(body, { 18, 18 }, bodyAngle + 90.0f, bodyColor); 
    
    // Башня
    DrawCircleV(pos, 10, turretColor);
    
    // Пушка
    float radians = bodyAngle * DEG2RAD;
    Vector2 barrelEnd = { pos.x + cosf(radians) * 25, pos.y + sinf(radians) * 25 };
    DrawLineEx(pos, barrelEnd, 6.0f, turretColor);
}

Rectangle Enemy::GetRect() const {
    return { pos.x - 20, pos.y - 20, 40, 40 };
||||||| empty tree
=======
        DrawCircleV(pos, 20.0f * progress, WHITE);
        return;
    }

    Color bodyColor = { 200, 200, 200, 255 };
    Color turretColor = { 120, 120, 120, 255 };
    Color trackColor = DARKGRAY;

    if (bodyAngle == 0.0f || bodyAngle == 180.0f) {
        DrawRectangle(pos.x - 20, pos.y - 22, 40, 6, trackColor);
        DrawRectangle(pos.x - 20, pos.y + 16, 40, 6, trackColor);
    } else {
        DrawRectangle(pos.x - 22, pos.y - 20, 6, 40, trackColor);
        DrawRectangle(pos.x + 16, pos.y - 20, 6, 40, trackColor);
    }

    Rectangle body = { pos.x, pos.y, 36, 36 }; 
    DrawRectanglePro(body, { 18, 18 }, bodyAngle + 90.0f, bodyColor); 
    DrawCircleV(pos, 10, turretColor);
    
    float radians = bodyAngle * DEG2RAD;
    Vector2 barrelEnd = { pos.x + cosf(radians) * 25, pos.y + sinf(radians) * 25 };
    DrawLineEx(pos, barrelEnd, 6.0f, turretColor);
}

Rectangle Enemy::GetRect() const {
    // УМЕНЬШЕННЫЙ ХИТБОКС (36x36)
    return { pos.x - 18, pos.y - 18, 36, 36 };
>>>>>>> 9be83ec840dd8e307a5c0de8c36cf501d4d676b5
}

void Enemy::TakeDamage(int dmg) {
    hp -= dmg;
    if (hp <= 0) active = false;
}
