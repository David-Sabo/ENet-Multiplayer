#include "Button.h"
#include "raylib.h"
#include "GameManager.h"
#include "networking.h"
#include <iostream>
#include "global.h"

std::vector<Button*>Button::buttons;

enum ButtonId{
	PLAY_BUTTON,
	SETTINGS_BUTTON,
	QUIT_BUTTON,
	HOST_BUTTON,
	JOIN_BUTTON
};

void Button::DrawButton(int posX, int posY, int width, int height, Color color) {
	DrawRectangle(posX, posY, width, height, color);
}

const char* labels2[2] = { "Host","Join" };

void Button::ButtonPressed() {
	int offset = 130;
	switch (id) {
	case PLAY_BUTTON:
		for (Button* b : Button::buttons)
			b->visible = false;
		for (int i = 0;i < 2;i++) {
			int posY = height / 2 - 50 + offset * i;
			new Button(width / 2 - 150, posY, 300, 100, BLACK, labels2[i], 30);
		}
		break;
	case QUIT_BUTTON:
		running = false;
		break;
	case HOST_BUTTON: {
		Server& server = Server::GetServerInstance();
		server.StartServer();
		GameManager::ChangeScene(WAITING_LOBBY);
		break;
	}
	case JOIN_BUTTON: {
		GetAndCreateClient()->StartClient();
		GameManager::ChangeScene(WAITING_LOBBY);
		break;
	}
	}
}

void Button::Update(){
	int centerX = posX + width / 2;
	int centerY = posY + height / 2;
	Rectangle button = { posX,posY,width,height };
	if(visible){
		DrawButton(posX, posY, width, height, color);
		if (text != nullptr) {
			int textWidth = MeasureText(text, 30);
			int textPosX = posX + (width - textWidth) / 2;
			int textPosY = posY + (height - fontSize) / 2;
			DrawText(text, textPosX, textPosY, 30, WHITE);
		}
		if (CheckCollisionPointRec(GetMousePosition(), button)) {
			color = GRAY;
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
				ButtonPressed();
		}
		else
			color = BLACK;
	}
}

Button::Button(int posX, int posY, int width, int height, Color color, const char* text,int fontSize) {
	this->posX = posX;
	this->posY = posY;
	this->width = width;
	this->height = height;
	this->color = color;
	this->text = text;
	this->fontSize = fontSize;
	id = buttons.size();
	buttons.push_back(this);
}