#pragma once
#define NOGDI
#define NOUSER
#define WIN32_LEAN_AND_MEAN
#include <enet/enet.h>
#include <vector>
#include <memory>
#include <unordered_map>
#include "Character.h"

class Server {
private:
	static ENetHost* server;
	ENetAddress address = { 0 };
private:
	Server() {};
	~Server();
public:
	void StartServer();
	static ENetHost* GetServer();
	static Server& GetServerInstance();
	void CheckForEvents();
	void Update();
};

class Client {
private:
	ENetHost* client;
	ENetAddress address;
public:
	void StartClient();
	void CheckForEvents();
	void Update();
	~Client();
public:
	ENetPeer* peer;
	int id;
};

class Networking {
public:
	static std::unordered_map<int,Client*>clients;
	static int playerId;

public:
	static Networking& GetNetInstance();
};

Client* GetAndCreateClient();

void ReceiveCharactersPacket(ENetPacket* packet);
void ReceiveMovementPacket(ENetPacket* packet);
void SendCharacterPosition(ENetPeer* peer, Vector2& pos,int id);

void SendPacket(ENetPeer* peer,ENetPacket* packet);
void SendUpdatePacket(ENetPeer* peer,int number);
void SendUpdatePacket(ENetPeer* peer, std::unordered_map<int, Character*>&characters);
