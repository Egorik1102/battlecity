#include "Tank.h"
#include "raylib.h"
#include <cmath>

Tank::Tank(Vector2 startPos) {
    pos = startPos;
    bodyAngle = -90.0f;
    hp = 100;
    speed = 150.0f;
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
}

void Tank::Draw() {
    // НАШ КЛАССИЧЕСКИЙ ТАНК, НО ЖЕЛТЫЙ
    Color bodyColor = { 240, 200, 50, 255 };   // Желтый
    Color turretColor = { 200, 160, 30, 255 }; // Темно-желтый
    Color trackColor = DARKGRAY;               // Темные гусеницы

    // Гусеницы (рисуем прямоугольники по бокам в зависимости от угла)
    if (bodyAngle == 0.0f || bodyAngle == 180.0f) {
        DrawRectangle(pos.x - 20, pos.y - 22, 40, 6, trackColor); // Верхняя
        DrawRectangle(pos.x - 20, pos.y + 16, 40, 6, trackColor); // Нижняя
    } else {
        DrawRectangle(pos.x - 22, pos.y - 20, 6, 40, trackColor); // Левая
        DrawRectangle(pos.x + 16, pos.y - 20, 6, 40, trackColor); // Правая
    }

    // Корпус (квадрат)
    Rectangle body = { pos.x, pos.y, 36, 36 }; 
    DrawRectanglePro(body, { 18, 18 }, bodyAngle + 90.0f, bodyColor); 
    
    // Башня
    DrawCircleV(pos, 10, turretColor);
    
    // Пушка
    float radians = bodyAngle * DEG2RAD;
    Vector2 barrelEnd = { pos.x + cosf(radians) * 25, pos.y + sinf(radians) * 25 };
    DrawLineEx(pos, barrelEnd, 6.0f, turretColor);
}

Rectangle Tank::GetRect() const {
    return { pos.x - 20, pos.y - 20, 40, 40 };
}

void Tank::TakeDamage(int dmg) {
    hp -= dmg;
    if (hp < 0) hp = 0;
}
