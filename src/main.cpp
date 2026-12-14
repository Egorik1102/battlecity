#include "raylib.h"
#include "Game.h"

int main() {
    const int screenWidth = 1400;
    const int screenHeight = 720;

    InitAudioDevice();
    InitWindow(screenWidth, screenHeight, "Battlecity - 2D Tanks");
    SetExitKey(KEY_NULL); // Отключаем закрытие окна на Esc
    SetTargetFPS(60);

    Game game;
    game.Run();

    CloseWindow();
    CloseAudioDevice();
    return 0;
}
