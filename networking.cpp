#include "networking.h"
#include <iostream>
#include "GameManager.h"
#include <cstring>

struct CharacterData {
	int id,key;
	Vector2 pos;
};

std::unordered_map<int,Client*>Networking::clients;
int Networking::playerId = 1;

Networking& Networking::GetNetInstance() {
	static Networking netInstance;
	return netInstance;
}

void SendPacket(ENetPeer* peer, ENetPacket* packet) {
	enet_peer_send(peer, 0, packet);
}

Client* GetAndCreateClient() {
	Client* client = new Client;
	Networking::clients[GameManager::myId] = client;
	return client;
}

void SendCharacterPosition(ENetPeer * peer, Vector2 &position,int id) {
	uint8_t buffer[2 + sizeof(Vector2)];
	int offset = 2;
	buffer[0] = MOVEMENT_PACKET;
	buffer[1] = id;
	memcpy(buffer + offset, &position, sizeof(Vector2));
	ENetPacket* packet = enet_packet_create(buffer, sizeof(buffer), ENET_PACKET_FLAG_UNRELIABLE_FRAGMENT);
	if (peer != nullptr)
		SendPacket(peer, packet);
	else
		enet_host_broadcast(Server::GetServer(), 0, packet);
}

void SendUpdatePacket(ENetPeer* peer, int number) {
	uint8_t buffer[2];
	buffer[0] = ID_PACKET;
	buffer[1] = number;
	ENetPacket* packet = enet_packet_create(buffer, sizeof(buffer), ENET_PACKET_FLAG_RELIABLE);
	if (peer != nullptr)
		SendPacket(peer, packet);
	else{
		std::cout<<"SendUpdatePacket() peer is null"<<std::endl;
		enet_host_broadcast(Server::GetServer(), 0, packet);
	}
		
}

void SendUpdatePacket(ENetPeer* peer, std::unordered_map<int, Character*>& characters) {
	uint8_t buffer[1024];
	buffer[0] = CHARACTERS_PACKET;
	size_t offset = 1;
	for (auto& [key, value] : characters) {
		CharacterData data;
		data.id = value->id;
		data.key = key;
		data.pos = value->position;
		memcpy(buffer+offset, &data, sizeof(CharacterData));
		offset += sizeof(CharacterData);
	}
	ENetPacket* packet = enet_packet_create(buffer, offset, ENET_PACKET_FLAG_RELIABLE);
	if (peer != nullptr)
		SendPacket(peer, packet);
	else {
		enet_host_broadcast(Server::GetServer(), 0, packet);
	}
}

void ReceiveCharactersPacket(ENetPacket* packet) {
	size_t offset = 1;
	while (offset + sizeof(CharacterData) <= packet->dataLength) {
		CharacterData data;
		memcpy(&data, packet->data + offset, sizeof(CharacterData));
		offset += sizeof(CharacterData);

		if (data.id <= 0)
			continue;

		auto it = GameManager::characters.find(data.id);
		if (it == GameManager::characters.end() || it->second == nullptr) {
			Character* character = new Character(GameManager::GetTexture('d'), data.id);
			character->id = data.id;
			character->position = data.pos;
			GameManager::characters[data.id] = character;
		} else if (data.id != GameManager::myId) {
			it->second->position = data.pos;
		}
	}
}

void ReceiveMovementPacket(ENetPacket* packet) {
	Vector2 pos;
	int id = packet->data[1];
	memcpy(&pos, &packet->data[2], sizeof(Vector2));
	if (GameManager::characters[id]) {
		GameManager::characters[id]->position = pos;
	}
}