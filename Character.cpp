#include "networking.h"
#include "Character.h"
#include "GameManager.h"
#include <iostream>

Character::Character(Texture2D texture,unsigned int id) : texture(texture) {
	this->id = id;
	if (texture.id == 0) {
		std::cout << "nu s-a putut incarca textura" << std::endl;
		return;
	}
	else {
		std::cout << "s-a incarcat textura" << std::endl;
	}
	GameManager::characters[id] = this;
	std::cout << "character's id: " << id << std::endl;
	std::cout << "myid: " << GameManager::myId << std::endl;
}

Vector2 Character::GetInput() {
	if (IsKeyDown(KEY_W))
		return { 0,-1 };
	if (IsKeyDown(KEY_A))
		return { -1,0 };
	if (IsKeyDown(KEY_S))
		return { 0,1};
	if (IsKeyDown(KEY_D))
		return { 1,0 };
	return { 0,0 };
}
Vector2& Character::GetPosition() {
	Vector2 direction = GetInput();
	position = { position.x + direction.x * speed,position.y + direction.y * speed };
	return position;
}

void Character::DrawCharacter(){
	DrawTexture(texture,(int)position.x,(int)position.y,WHITE);
}
Character::~Character() {
	UnloadTexture(texture);
}

void Character::Update(ENetPeer *peer) {
	position = GetPosition();
	ENetPacket* packet = enet_packet_create(&position, sizeof(position), ENET_PACKET_FLAG_UNRELIABLE_FRAGMENT);
	if (peer != nullptr)
		SendCharacterPosition(peer,position,GameManager::myId);
	else
		SendCharacterPosition(nullptr, position, GameManager::myId);
		
}