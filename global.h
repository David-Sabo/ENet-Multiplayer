#pragma once
#include "raylib.h"

extern Color BackgroundColor;
extern bool running;
extern int width, height, tileSize;
constexpr int rows = 10,columns =20;
extern int map[rows][columns];
void DrawMap();