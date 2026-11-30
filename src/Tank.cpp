#include "Tank.h"
#include "raylib.h"
#include <cmath>

Tank::Tank(Vector2 startPos) {
    pos = startPos;
    bodyAngle = -90.0f;
    hp = 100;
    speed = 150.0f;
    shootTimer = 1.0f; // Сразу готов к выстрелу
}

void Tank::Update(float dt) {
    bool isMoving = false;
    if (IsKeyPressed(KEY_W) || IsKeyDown(KEY_W)) { bodyAngle = -90.0f; isMoving = true; }
    if (IsKeyPressed(KEY_S) || IsKeyDown(KEY_S)) { bodyAngle = 90.0f;  isMoving = true; }
    if (IsKeyPressed(KEY_A) || IsKeyDown(KEY_A)) { bodyAngle = 180.0f; isMoving = true; }
    if (IsKeyPressed(KEY_D) || IsKeyDown(KEY_D)) { bodyAngle = 0.0f;   isMoving = true; }

    if (isMoving) {
        float radians = bodyAngle * DEG2RAD;
        pos.x += cosf(radians) * speed * dt;
        pos.y += sinf(radians) * speed * dt;
    }

    // Таймер кулдауна
    if (shootTimer < 1.0f) shootTimer += dt;
}

void Tank::Draw() {
    Color bodyColor = { 240, 200, 50, 255 };
    Color turretColor = { 200, 160, 30, 255 };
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
    
    DrawLineEx(pos, barrelEnd, 6.0f, LIME);
    DrawCircleV(pos, 10, GREEN); // Башня
}

Rectangle Tank::GetRect() const {
    return { pos.x - 18, pos.y - 18, 36, 36 };
    DrawLineEx(pos, barrelEnd, 6.0f, turretColor);
}

Rectangle Tank::GetRect() const { return { pos.x - 20, pos.y - 20, 40, 40 }; }
void Tank::TakeDamage(int dmg) { hp -= dmg; if (hp < 0) hp = 0; }
