#pragma once
#include "raylib.h"

class Tank {
public:
    Vector2 pos;
<<<<<<< HEAD
    float bodyAngle; // 0, 90, 180, 270
    int hp;
    float speed;
||||||| empty tree
=======
    float bodyAngle;
    int hp;
    float speed;
    float shootTimer; // <--- ТАЙМЕР КУЛДАУНА
>>>>>>> 9be83ec840dd8e307a5c0de8c36cf501d4d676b5

    Tank(Vector2 startPos);
    void Update(float dt);
    void Draw();
    Rectangle GetRect() const;
    void TakeDamage(int dmg);
};
