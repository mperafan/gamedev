#include "player.h"
#include "raymath.h"

static Vector2 playerPos = {400, 225};
static float speed = 300.0f;
static Texture2D playerSprite;

void InitPlayer()
{
    Image img = LoadImage("../assets/textures/girl.png");
    
    ImageResize(&img, img.width / 8, img.height / 8);
    
    playerSprite = LoadTextureFromImage(img);
    UnloadImage(img); 
    
    SetTextureFilter(playerSprite, TEXTURE_FILTER_POINT);   
}

void UpdatePlayer(Vector2 movement)
{
    float dt = GetFrameTime();

    if (Vector2Length(movement) > 0)
        movement = Vector2Normalize(movement);

    playerPos.x += movement.x * speed * dt;
    playerPos.y += movement.y * speed * dt;

    float halfWidth = (float)playerSprite.width / 2.0f;
    float halfHeight = (float)playerSprite.height / 2.0f;

    if (playerPos.x < halfWidth) 
        playerPos.x = halfWidth;
    if (playerPos.x > GetScreenWidth() - halfWidth) 
        playerPos.x = (float)GetScreenWidth() - halfWidth;

    if (playerPos.y < halfHeight) 
        playerPos.y = halfHeight;
    if (playerPos.y > GetScreenHeight() - halfHeight) 
        playerPos.y = (float)GetScreenHeight() - halfHeight;
}
void DrawPlayer()
{
    Vector2 origin = { (float)playerSprite.width / 2.0f, (float)playerSprite.height / 2.0f };
    Rectangle source = { 0.0f, 0.0f, (float)playerSprite.width, (float)playerSprite.height };
    Rectangle dest = { playerPos.x, playerPos.y, (float)playerSprite.width, (float)playerSprite.height };
    
    DrawTexturePro(playerSprite, source, dest, origin, 0.0f, WHITE);
}

void UnloadPlayer()
{
    UnloadTexture(playerSprite);
}

Vector2 GetPlayerPos()
{
    return playerPos;
}