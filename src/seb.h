#ifndef SEB_H
#define SEB_H

#include "raylib.h"

void InitSeb();
void UpdateSeb(Vector2 playerPos);
bool PlayerTouchesSeb(Vector2 playerPos);
void DrawSeb();
void UnloadSeb();

#endif