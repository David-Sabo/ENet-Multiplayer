#include <iostream>
#include "GameManager.h"
#include "global.h"
#include "Character.h"
#include "networking.h"
#include "Button.h"


int main(int argc,char* argv[]) {
	SetTargetFPS(60);
	InitWindow(width,height,"Test");
	GameManager::ChangeScene(MAIN_MENU);
	while (!WindowShouldClose() && running) {
		BeginDrawing();
		GameManager::Update();
		ClearBackground(BackgroundColor);
		EndDrawing();
	}
	CloseWindow();
	return 0;
}
