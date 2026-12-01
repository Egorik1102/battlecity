#include "Sprites.h"
#include <cmath>

// ===== Вспомогательная функция: повёрнутый прямоугольник =====
// Рисует деталь танка в локальных координатах (когда танк смотрит ВВЕРХ),
// затем корректно поворачивает её вместе с танком.
//   center      — позиция центра танка (мировые координаты)
//   localCx,
//   localCy     — смещение центра детали относительно центра танка
//                 в локальной системе (танк смотрит вверх): +X = вправо, +Y = вниз
//   w, h        — размер детали (в локальной системе, до поворота)
//   angle       — угол танка в градусах: 0=вправо, 90=вниз, 180=влево, -90=вверх
//   color       — цвет
//
// Надёжная реализация: сама считает 4 вершины прямоугольника и рисует
// через DrawTriangle. Не зависит от особенностей DrawRectanglePro.
static void DrawRotatedRect(Vector2 center, float localCx, float localCy,
                            float w, float h, float angle, Color color) {
    // В игре angle = -90° (вверх) должно соответствовать локальному 0° (без поворота).
    // Значит, угол поворота локальной системы = angle + 90°.
    float rotDeg = angle + 90.0f;
    float rotRad = rotDeg * DEG2RAD;
    float cs = cosf(rotRad);
    float sn = sinf(rotRad);

    // Поворачиваем локальное смещение детали вокруг центра танка.
    float dx = localCx * cs - localCy * sn;
    float dy = localCx * sn + localCy * cs;

    // Мировая позиция центра детали.
    float pcx = center.x + dx;
    float pcy = center.y + dy;

    // 4 угла прямоугольника в локальных координатах детали (до поворота):
    //   0 = верх-лево, 1 = верх-право, 2 = низ-право, 3 = низ-лево
    float hx = w / 2.0f;
    float hy = h / 2.0f;
    float lx[4] = { -hx,  hx,  hx, -hx };
    float ly[4] = { -hy, -hy,  hy,  hy };

    // Поворачиваем углы вокруг центра детали и сдвигаем в мировые координаты.
    Vector2 v[4];
    for (int i = 0; i < 4; ++i) {
        v[i].x = pcx + lx[i] * cs - ly[i] * sn;
        v[i].y = pcy + lx[i] * sn + ly[i] * cs;
    }

    // Рисуем 2 треугольника (raylib требует вершины CW по часовой стрелке).
    // Порядок 0→1→2→3 уже CW в экранной системе (Y вниз) при rotDeg=0.
    DrawTriangle(v[0], v[1], v[2], color);
    DrawTriangle(v[0], v[2], v[3], color);
}

// ===== Танк в стиле оригинала =====
// Локальная система координат (до поворота), танк смотрит ВВЕРХ:
//   Гусеницы: две вертикальные полосы по бокам (x = ±15, размер 8x36)
//   Корпус: центральный прямоугольник (x = 0, размер 18x36)
//   Башня: круг в центре
//   Ствол: тонкий прямоугольник от центра вверх (локально y < 0)
void DrawTankSprite(Vector2 pos, float angle,
                    Color bodyColor, Color turretColor,
                    Color trackColor, Color barrelColor,
                    int trackFrame) {
    // ----- Гусеницы (две полосы по бокам) -----
    // Левая гусеница: локальный центр (-15, 0), размер 8x36
    DrawRotatedRect(pos, -15.0f, 0.0f, 8, 36, angle, trackColor);
    // Правая гусеница: локальный центр (+15, 0), размер 8x36
    DrawRotatedRect(pos,  15.0f, 0.0f, 8, 36, angle, trackColor);

    // Деления на гусеницах (3 прямоугольника на каждой, со смещением для анимации)
    // frame 0: деления в позициях -12, 0, +12
    // frame 1: деления в позициях -8, 4, +16 (сдвинуты на 4)
    float offsets[3];
    if (trackFrame == 0) {
        offsets[0] = -12.0f; offsets[1] = 0.0f; offsets[2] = 12.0f;
    } else {
        offsets[0] = -8.0f;  offsets[1] = 4.0f;  offsets[2] = 16.0f;
    }
    Color treadDark = { 30, 30, 30, 255 };
    for (int i = 0; i < 3; ++i) {
        DrawRotatedRect(pos, -15.0f, offsets[i], 8, 4, angle, treadDark);
        DrawRotatedRect(pos,  15.0f, offsets[i], 8, 4, angle, treadDark);
    }

    // ----- Корпус -----
    // Центральный прямоугольник: локальный центр (0, 0), размер 18x32
    DrawRotatedRect(pos, 0.0f, 0.0f, 18, 32, angle, bodyColor);

    // Тёмная окантовка корпуса (тонкая рамка)
    Color bodyDark = {
        (unsigned char)(bodyColor.r * 0.5f),
        (unsigned char)(bodyColor.g * 0.5f),
        (unsigned char)(bodyColor.b * 0.5f),
        255
    };
    DrawRotatedRect(pos, 0.0f, -16.0f, 18, 2, angle, bodyDark);  // верх
    DrawRotatedRect(pos, 0.0f,  16.0f, 18, 2, angle, bodyDark);  // низ

    // ----- Башня (круг в центре) -----
    DrawCircleV(pos, 8.0f, turretColor);
    // Тёмный контур башни
    DrawCircleLinesV(pos, 8.0f, bodyDark);

    // ----- Ствол -----
    // Локально ствол идёт вверх от центра: от (0, -4) до (0, -22)
    // Рисуем как тонкий прямоугольник: локальный центр (0, -13), размер 4x18
    DrawRotatedRect(pos, 0.0f, -13.0f, 4, 18, angle, barrelColor);
    // Утолщение на конце ствола
    DrawRotatedRect(pos, 0.0f, -22.0f, 6, 4, angle, barrelColor);
}

// ===== Орёл (база) =====
void DrawEagleSprite(Rectangle rect, bool destroyed) {
    if (destroyed) {
        // Разрушенный орёл: чёрный квадрат с белым крестом X
        DrawRectangleRec(rect, BLACK);
        DrawLineEx({ rect.x, rect.y },
                   { rect.x + rect.width, rect.y + rect.height }, 4, WHITE);
        DrawLineEx({ rect.x + rect.width, rect.y },
                   { rect.x, rect.y + rect.height }, 4, WHITE);
        return;
    }

    // Живой орёл: серый силуэт на тёмном фоне
    // Фон тайла (чёрный, чтобы выделить орла)
    DrawRectangleRec(rect, { 20, 20, 20, 255 });

    Color eagle  = { 200, 200, 200, 255 };  // светло-серый
    Color eagleD = { 120, 120, 120, 255 };  // тёмно-серый (тени)
    Color beak   = { 240, 200, 50, 255 };   // жёлтый клюв
    Color eye    = { 30, 30, 30, 255 };     // чёрный глаз

    float cx = rect.x + rect.width / 2.0f;

    // Крылья (раскинутые в стороны) — широкий прямоугольник
    DrawRectangleRec({ rect.x + 4, rect.y + 16, rect.width - 8, 8 }, eagle);
    DrawRectangleRec({ rect.x + 2, rect.y + 18, rect.width - 4, 4 }, eagle);
    // Кончики крыльев (тёмные)
    DrawRectangleRec({ rect.x + 2, rect.y + 22, 4, 4 }, eagleD);
    DrawRectangleRec({ rect.x + rect.width - 6, rect.y + 22, 4, 4 }, eagleD);

    // Тело (вертикальный овал/прямоугольник в центре)
    DrawRectangleRec({ cx - 5, rect.y + 14, 10, 16 }, eagle);
    DrawRectangleRec({ cx - 5, rect.y + 26, 10, 4 }, eagleD);  // низ тела

    // Голова (квадрат сверху тела)
    DrawRectangleRec({ cx - 4, rect.y + 8, 8, 8 }, eagle);

    // Клюв (жёлтый, смотрит вверх)
    DrawTriangle(
        { cx,        rect.y + 4 },      // верхняя точка
        { cx - 3,    rect.y + 10 },     // левая нижняя
        { cx + 3,    rect.y + 10 },     // правая нижняя
        beak
    );

    // Глаз (чёрная точка)
    DrawRectangleRec({ cx + 1, rect.y + 10, 2, 2 }, eye);

    // Хвост (внизу)
    DrawRectangleRec({ cx - 4, rect.y + 30, 8, 4 }, eagleD);

    // Лапы (две полоски внизу)
    DrawRectangleRec({ cx - 4, rect.y + 34, 2, 3 }, eagleD);
    DrawRectangleRec({ cx + 2, rect.y + 34, 2, 3 }, eagleD);
}

// ===== Кирпич в стиле оригинала =====
// Тайл 40x40, разделённый на 4 кирпича (2x2), со смещением рядов как настоящая кладка.
void DrawBrickSprite(Rectangle r) {
    Color brick     = { 200, 80, 50, 255 };   // кирпично-красный
    Color brickDark = { 120, 40, 20, 255 };   // тёмные швы
    Color brickLight= { 230, 120, 80, 255 };  // светлый блик

    // Базовая заливка
    DrawRectangleRec(r, brick);

    // Верхний ряд кирпичей (2 штуки) — со смещением шва в центр
    // Левый кирпич: x=[r.x, r.x+20], y=[r.y, r.y+20]
    // Правый кирпич: x=[r.x+20, r.x+40], y=[r.y, r.y+20]
    // Блик на каждом кирпиче (верхний-левый угол)
    DrawRectangleRec({ r.x + 1, r.y + 1, 18, 3 }, brickLight);
    DrawRectangleRec({ r.x + 21, r.y + 1, 18, 3 }, brickLight);

    // Нижний ряд кирпичей (2 штуки) — со смещением шва по краям
    // Левый половинка: x=[r.x, r.x+10]
    // Центральный кирпич: x=[r.x+10, r.x+30]
    // Правый половинка: x=[r.x+30, r.x+40]
    DrawRectangleRec({ r.x + 11, r.y + 21, 18, 3 }, brickLight);
    DrawRectangleRec({ r.x + 1,  r.y + 21, 8, 3 }, brickLight);
    DrawRectangleRec({ r.x + 31, r.y + 21, 8, 3 }, brickLight);

    // Швы (тёмные линии)
    // Горизонтальный шов посередине
    DrawLine((int)r.x, (int)(r.y + r.height / 2),
             (int)(r.x + r.width), (int)(r.y + r.height / 2), brickDark);
    // Вертикальный шов в верхнем ряду (посередине)
    DrawLine((int)(r.x + r.width / 2), (int)r.y,
             (int)(r.x + r.width / 2), (int)(r.y + r.height / 2), brickDark);
    // Вертикальные швы в нижнем ряду (на 1/4 и 3/4)
    DrawLine((int)(r.x + r.width / 4), (int)(r.y + r.height / 2),
             (int)(r.x + r.width / 4), (int)(r.y + r.height), brickDark);
    DrawLine((int)(r.x + 3 * r.width / 4), (int)(r.y + r.height / 2),
             (int)(r.x + 3 * r.width / 4), (int)(r.y + r.height), brickDark);

    // Тёмная окантовка всего тайла
    DrawRectangleLinesEx(r, 1, brickDark);
}

// ===== Сталь в стиле оригинала =====
void DrawSteelSprite(Rectangle r) {
    Color steel     = { 170, 170, 180, 255 };  // светло-серый
    Color steelDark = { 80, 80, 90, 255 };     // тёмная окантовка
    Color steelLight= { 220, 220, 230, 255 };  // блик

    // Базовая заливка
    DrawRectangleRec(r, steel);

    // Внутренний прямоугольник (объём)
    Rectangle inner = { r.x + 4, r.y + 4, r.width - 8, r.height - 8 };
    DrawRectangleRec(inner, steel);
    DrawRectangleLinesEx(inner, 1, steelDark);

    // Блик в верхнем-левом углу
    DrawLine((int)(r.x + 4), (int)(r.y + 4),
             (int)(r.x + r.width - 4), (int)(r.y + 4), steelLight);
    DrawLine((int)(r.x + 4), (int)(r.y + 4),
             (int)(r.x + 4), (int)(r.y + r.height - 4), steelLight);

    // Тёмная окантовка всего тайла
    DrawRectangleLinesEx(r, 2, steelDark);
}

// ===== Анимация появления (8-конечная звёздочка) =====
// В оригинале звезда мигает цветами: белый → жёлтый → красный, размер пульсирует.
void DrawSpawnAnimation(Vector2 pos, float t) {
    // t = 0..1 (прогресс анимации)
    // 4 кадра, каждый по 25% длительности
    int frame = (int)(t * 4.0f) % 4;

    // Цвет и размер по кадрам
    Color c;
    float size;
    switch (frame) {
        case 0: c = WHITE;  size = 14.0f; break;
        case 1: c = YELLOW; size = 18.0f; break;
        case 2: c = RED;    size = 22.0f; break;
        case 3: c = WHITE;  size = 18.0f; break;
        default: c = WHITE; size = 18.0f; break;
    }

    // 4 линии: горизонталь, вертикаль, две диагонали — образуют 8-конечную звезду
    float diag = size * 0.7f;
    DrawLineEx({ pos.x - size, pos.y },         { pos.x + size, pos.y },         4, c);
    DrawLineEx({ pos.x, pos.y - size },         { pos.x, pos.y + size },         4, c);
    DrawLineEx({ pos.x - diag, pos.y - diag },  { pos.x + diag, pos.y + diag },  4, c);
    DrawLineEx({ pos.x - diag, pos.y + diag },  { pos.x + diag, pos.y - diag },  4, c);

    // Центральный квадратик для яркости
    DrawRectangleRec({ pos.x - 3, pos.y - 3, 6, 6 }, c);
}
