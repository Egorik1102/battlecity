#pragma once
#include "raylib.h"

class Tank {
public:
    Vector2 pos;
    float bodyAngle;
    int hp;
    float speed;
    float shootTimer;

    Tank(Vector2 startPos);
    void Update(float dt);
    void Draw();
    Rectangle GetRect() const;
    void TakeDamage(int dmg);
};
