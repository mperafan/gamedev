#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

void InitPlayer();
void UpdatePlayer(Vector2 movement);
void DrawPlayer();
void UnloadPlayer();
Vector2 GetPlayerPos();

#endif