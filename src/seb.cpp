#include "raylib.h"
#include "raymath.h"
#include "seb.h"
#include "hearts.h"

static Vector2 sebPos;
static Texture2D sebTex;
static float sebRadius;

static Texture2D kiss;
static int kissCount = 0;
static Sound kissSound;
Color kissColor = {203, 7, 73, 185};

static bool wasTouching = false;

void InitSeb()
{
    Image img = LoadImage("../assets/textures/seb.png");

    ImageResize(&img, img.width/4, img.height/4);

    sebTex = LoadTextureFromImage(img);
    UnloadImage(img);

    sebRadius = sebTex.width * 0.3f;
    sebPos = (Vector2){200,200};

    kissSound = LoadSound("../assets/sounds/kiss.mp3");
    kiss = LoadTexture("../assets/textures/kiss.png");
    SetSoundPitch(kissSound, 1.5f);
    SetTextureFilter(sebTex, TEXTURE_FILTER_POINT);
}

bool PlayerTouchesSeb(Vector2 playerPos)
{
    float playerRadius = 20.0f;

    return CheckCollisionCircles(playerPos, playerRadius, sebPos, sebRadius);
}

static void RespawnSeb()
{
    int r = (int)sebRadius;
    int margin = 10;

    sebPos.x = GetRandomValue(r + margin, GetScreenWidth() - r - margin);
    sebPos.y = GetRandomValue(r + margin, GetScreenHeight() - r - margin);
}

void UpdateSeb(Vector2 playerPos)
{
    bool touching = PlayerTouchesSeb(playerPos);

    if (touching && !wasTouching)
    {
        PlaySound(kissSound);
        SpawnHearts(sebPos);
        kissCount++;
        RespawnSeb();
    }

    wasTouching = touching;
}

void UnloadSeb()
{
    UnloadTexture(sebTex);
    UnloadTexture(kiss);
    UnloadSound(kissSound);
}

void DrawSeb()
{
    DrawTexture(sebTex, sebPos.x - sebTex.width/2, sebPos.y - sebTex.height/2, WHITE);

    // debug hitbox
    //DrawCircleLines(sebPos.x, sebPos.y, sebRadius, RED);
    //DrawRectangleLines(10,10,kiss.width,kiss.height,RED);
    DrawTextureEx(kiss, (Vector2){10,10}, 0, 0.05f, WHITE);
    DrawText(TextFormat(" %i", kissCount), 60, 10, 40, kissColor);
}