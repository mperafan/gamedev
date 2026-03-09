#include "raylib.h"
#include "player.h"
#include "controls.h"
#include "seb.h"
#include "hearts.h"

int main()
{
    InitWindow(800, 450, "game");
    InitAudioDevice();

    SetTargetFPS(60);

    Music music = LoadMusicStream("../assets/sounds/cozymusic.mp3");
    SetMusicVolume(music, 0.2f);
    PlayMusicStream(music);

    InitPlayer();
    InitSeb();
    InitHearts();

    while (!WindowShouldClose())
    {
        UpdateMusicStream(music);

        Vector2 movement = GetMovementInput();
        UpdatePlayer(movement);
        UpdateHearts();
        UpdateSeb(GetPlayerPos());

        BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawSeb();
        DrawPlayer();
        DrawHearts();

        EndDrawing();
    }

    UnloadPlayer();
    UnloadSeb();
    UnloadHearts();
    UnloadMusicStream(music);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}