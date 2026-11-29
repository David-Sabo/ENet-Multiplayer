#include "networking.h"
#include <iostream>
#include <vector>
#include "GameManager.h"

void Client::StartClient() {
	if (enet_initialize() != 0) {
		std::cout << "couldn't initialize ENet" << std::endl;
		return;
	}
	else {
		std::cout << "succesfully initialized ENet" << std::endl;
	}
	client = enet_host_create(NULL, 1, 1, 0, 0);
	if (client == nullptr) {
		std::cout << "couldn't create a client" << std::endl;
		return;
	}
	else {
		std::cout << "succesfully created a client" << std::endl;
	}
	address.port = 7777;
	enet_address_set_host(&address,"127.0.0.1");
	peer = enet_host_connect(client, &address, 1, 0);
	if (peer == nullptr) {
		std::cout << "couldn't initialize a peer" << std::endl;
	}
	else {
		std::cout << "succesfully initialized a peer" << std::endl;
	}
	ENetEvent event;
	if (enet_host_service(client, &event, 5000) > 0 && event.type == ENET_EVENT_TYPE_CONNECT) {
		std::cout << "connection to " << address.host << " succeeded" << std::endl;
	}
	else
		std::cout << "connection to " << address.host << " didn't succeed" << std::endl;
	GameManager::myId = Networking::playerId;
	Networking::clients[GameManager::myId] = this;
	GameManager::idToPeer[GameManager::myId] = peer;
	SendUpdatePacket(peer,++Networking::playerId);
}
void Client::CheckForEvents() {
	ENetEvent event;
	while (enet_host_service(client, &event, 0) > 0) {
		switch (event.type) {
		case ENET_EVENT_TYPE_RECEIVE:
			int type = static_cast<int>(event.packet->data[0]);
			if (event.peer != nullptr) {
				switch (type) {
				case MOVEMENT_PACKET:
					ReceiveMovementPacket(event.packet);
					break;
				case ID_PACKET:
					Networking::playerId = event.packet->data[1];
					break;
					
				case CHARACTERS_PACKET:
					ReceiveCharactersPacket(event.packet);
					break;
				}
			}
			enet_packet_destroy(event.packet);
			break;
		}
	}
}
void Client::Update() {
	CheckForEvents();
}


Client::~Client() {
	std::cout << "client destructor called"<<std::endl;
	enet_host_destroy(client);
	enet_deinitialize();
}

