#include "hearts.h"
#include "raymath.h"

#define MAX_HEARTS 30
#define HEART_FRAMES 5 

typedef struct
{
    Vector2 pos;
    Vector2 speed;
    float life;
    int currentFrame;
    float frameCounter;
} Heart;

static Heart hearts[MAX_HEARTS];
static Texture2D heartTex;

void InitHearts()
{
    heartTex = LoadTexture("../assets/textures/heartsprite.png");
}

void SpawnHearts(Vector2 pos)
{
    for (int i = 0; i < MAX_HEARTS; i++)
    {
        if (hearts[i].life <= 0)
        {
            hearts[i].pos = pos;
            hearts[i].speed = (Vector2){
                (float)GetRandomValue(-20, 20) / 10.0f,
                (float)GetRandomValue(-30, -10) / 10.0f
            };
            hearts[i].life = 1.0f;
            hearts[i].currentFrame = 0;
            hearts[i].frameCounter = 0;
            break;
        }
    }
}

void UpdateHearts()
{
    for (int i = 0; i < MAX_HEARTS; i++)
    {
        if (hearts[i].life > 0)
        {
            hearts[i].pos = Vector2Add(hearts[i].pos, hearts[i].speed);
            hearts[i].life -= 0.015f;

            hearts[i].frameCounter += GetFrameTime();
            if (hearts[i].frameCounter >= 0.08f) 
            {
                hearts[i].frameCounter = 0;
                hearts[i].currentFrame = (hearts[i].currentFrame + 1) % HEART_FRAMES;
            }
        }
    }
}

void DrawHearts()
{
    float frameWidth = (float)heartTex.width / HEART_FRAMES;
    float frameHeight = (float)heartTex.height;

    for (int i = 0; i < MAX_HEARTS; i++)
    {
        if (hearts[i].life > 0)
        {
            Rectangle source = { (float)hearts[i].currentFrame * frameWidth, 0, frameWidth, frameHeight };
            Rectangle dest = { hearts[i].pos.x, hearts[i].pos.y, frameWidth, frameHeight };
            Vector2 origin = { frameWidth / 2.0f, frameHeight / 2.0f };

            DrawTexturePro(heartTex, source, dest, origin, 0.0f, Fade(WHITE, hearts[i].life));
        }
    }
}

void UnloadHearts()
{
    UnloadTexture(heartTex);
}