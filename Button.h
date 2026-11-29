#pragma once
#include <vector>
#include "raylib.h"

class Button {
public:
	int id,posX, posY, width, height,fontSize;
	Color color;
	static std::vector<Button*>buttons;
	bool visible = true;
public:
	Button(int posX, int posY, int width, int height, Color color, const char* text = nullptr,int fontSize = 30);
	void Update();
private:
	void DrawButton(int posX, int posY, int width, int height, Color color);
	void ButtonPressed();
private:
	const char* text = nullptr;
};
