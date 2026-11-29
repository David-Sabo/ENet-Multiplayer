#pragma once
#include "raylib.h"
#include "global.h"
#include <enet/enet.h>
class Character {
private:
	int speed = 100;
	Texture2D texture = { 0 };
public:
	Vector2 position = {(float)width / 2,(float)height / 2 };
	int id;
private:
	Vector2 GetInput();
public:
	Character(Texture2D texture,unsigned int id);
	~Character();
	Vector2& GetPosition();
	void DrawCharacter();
	void Update(ENetPeer *peer);
};