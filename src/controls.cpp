#include "controls.h"

Vector2 GetMovementInput()
{
    Vector2 movement = {0,0};

    if(IsKeyDown(KEY_RIGHT)) movement.x += 1;
    if(IsKeyDown(KEY_LEFT))  movement.x -= 1;
    if(IsKeyDown(KEY_UP))    movement.y -= 1;
    if(IsKeyDown(KEY_DOWN))  movement.y += 1;

    return movement;
}