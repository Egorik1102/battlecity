#pragma once
#include "raylib.h"

// ===== Общие функции отрисовки в стиле оригинального Battle City (NES) =====
// Используются классами Tank, Enemy, Map, чтобы избежать дублирования кода.

// Рисует танк в стиле оригинала: гусеницы по бокам, корпус, башня, ствол.
//   pos         — центр танка (мировые координаты)
//   angle       — угол в градусах (0=вправо, 90=вниз, 180=влево, -90=вверх)
//   bodyColor   — цвет корпуса (жёлтый для игрока, серый для врага)
//   turretColor — цвет башни
//   trackColor  — цвет гусениц
//   barrelColor — цвет ствола
//   frame       — кадр анимации гусениц (0 или 1), для движения
void DrawTankSprite(Vector2 pos, float angle,
                    Color bodyColor, Color turretColor,
                    Color trackColor, Color barrelColor,
                    int trackFrame);

// Рисует орла (базу) в прямоугольнике rect.
// Если destroyed=true — рисует разрушенный орёл (чёрный с белым X).
void DrawEagleSprite(Rectangle rect, bool destroyed);

// Рисует кирпичный тайл в стиле оригинала (кирпичная кладка 2x2).
void DrawBrickSprite(Rectangle r);

// Рисует стальной тайл в стиле оригинала (светло-серый с окантовкой и бликом).
void DrawSteelSprite(Rectangle r);

// Рисует анимацию появления (8-конечная звёздочка, мигает цветами).
//   pos — центр
//   t   — прогресс от 0.0 до 1.0 (0 = начало, 1 = конец анимации)
void DrawSpawnAnimation(Vector2 pos, float t);
