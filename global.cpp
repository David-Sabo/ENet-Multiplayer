#include "raylib.h"
#include "global.h"

Color tile = GRAY;
Color BackgroundColor = WHITE;
bool running = true;
int width = 1280, height = 720,tileSize = 64;
int map[rows][columns] = {
{1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
{1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
{1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
{1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
{1,1,1,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1},
{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0},
{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0},
{0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0}
};
void DrawMap() {
	for (int i = 0;i < rows;i++) {
		for (int j = 0;j < columns;j++) {
			if (map[i][j] == 0)
				tile = GRAY;
			else if (map[i][j] == 1)
				tile = BLACK;
			DrawRectangle(j * tileSize, i * tileSize, tileSize, tileSize, tile);
		}
	}
}