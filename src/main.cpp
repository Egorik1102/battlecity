#include "raylib.h"
#include "Game.h"

int main() {
    const int screenWidth = 1400; // Было 1280, добавили 120px под HUD
    const int screenHeight = 720;

    InitAudioDevice();
    InitWindow(screenWidth, screenHeight, "Battlecity - 2D Tanks");
    SetTargetFPS(60);

    Game game;
    game.Run();

    CloseWindow();
    CloseAudioDevice();
    return 0;
}
