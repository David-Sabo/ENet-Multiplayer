#include "networking.h"
#include "global.h"
#include "GameManager.h"
#include <iostream>
#include <cstring>

ENetHost* Server::server = nullptr;

Server& Server::GetServerInstance() {
	static Server instance;
	return instance;
}

ENetHost* Server::GetServer() {
	return Server::GetServerInstance().server;
}

void Server::StartServer() {
	address.host = ENET_HOST_ANY;
	address.port = 7777;
	if (enet_initialize() !=0) {
		std::cout << "nu s-a putut initializa ENet" << std::endl;
		return;
	}
	else
		std::cout << "ENet s-a initializat cu succes"<<std::endl;
	server = enet_host_create(&address, 2, 1, 0, 0);
	if (server == NULL) {
		std::cout << "nu s-a putut crea un server"<<std::endl;
		return;
	}
	else
		std::cout << "s-a creat un server cu succes cu portul "<<address.port<< std::endl;
	}

void Server::CheckForEvents() {
	ENetEvent event;
	while (enet_host_service(Server::GetServer(), &event, 0) > 0) {
		switch (event.type) {
		case ENET_EVENT_TYPE_CONNECT:
			std::cout << "cineva s-a conectat"<<std::endl;
			std::cout << "peer's port: " << event.peer->address.port << std::endl;
			std::cout << "peers's host: " << event.peer->address.host << std::endl;
			SendUpdatePacket(nullptr,GameManager::characters);
			break;
		case ENET_EVENT_TYPE_RECEIVE:
			int type = static_cast<int>(event.packet->data[0]);
			switch (type) {
			case CHARACTERS_PACKET: {
				ReceiveCharactersPacket(event.packet);
				ENetPacket* packet = enet_packet_create(event.packet->data, event.packet->dataLength, ENET_PACKET_FLAG_RELIABLE);
				enet_host_broadcast(Server::GetServer(), 0, packet);
				break;
			}
			case MOVEMENT_PACKET : {
				uint8_t buffer[2+sizeof(Vector2)];
				Vector2 pos;
				int id = event.packet->data[1];
				memcpy(&pos, &event.packet->data[2], sizeof(Vector2));
				memcpy(buffer, event.packet->data, event.packet->dataLength);
				if (GameManager::characters[id] != nullptr)
					GameManager::characters[id]->position = pos;
				ENetPacket* packet = enet_packet_create(buffer,sizeof(buffer),ENET_PACKET_FLAG_UNRELIABLE_FRAGMENT);
				enet_host_broadcast(Server::GetServer(), 0, packet);
				break;
			}
			case ID_PACKET: {
				int id = event.packet->data[1];
				Networking::playerId = event.packet->data[1];
				ENetPacket* packet = enet_packet_create(&id, sizeof(int), ENET_PACKET_FLAG_RELIABLE);
				enet_host_broadcast(Server::GetServer(), 0, packet);
				break;
			}
			default:
				std::cout << "Unknown packet type" << std::endl;
			}
			
		}
		enet_packet_destroy(event.packet);
	}
}
void Server::Update() {
	CheckForEvents();
}


Server::~Server() {
	enet_host_destroy(server);
	enet_deinitialize();
}