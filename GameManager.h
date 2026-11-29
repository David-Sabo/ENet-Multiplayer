#pragma once
#define NOGDI
#define NOUSER
#define WIN32_LEAN_AND_MEAN
#include <enet/enet.h>
#include <memory>
#include <unordered_map>
#include "Button.h"
#include <optional>
#include "Character.h"

enum MenuState {
	MAIN_MENU,
	WAITING_LOBBY
};

enum PacketType : uint8_t {
	MOVEMENT_PACKET = 1,
	ID_PACKET = 2,
	CHARACTERS_PACKET = 3
};

class Scene {
public:
	int SceneId = 0;
public:
	virtual void Update() = 0;
	virtual void Initialize() = 0;
	virtual void Deinitialize() = 0;
};


class MainMenu : public Scene {
public:
	void Initialize() override;
	void Update() override;
	void Deinitialize() override;
public:
	~MainMenu() {
		Deinitialize();
	}
};

class WaitingLobby : public Scene {
public:
	void Initialize() override;
	void Update() override;
	void Deinitialize() override;
	static WaitingLobby& GetWaitingLobby();
	~WaitingLobby(){
		Deinitialize();
	}
};

namespace GameManager {
	extern int myId;
	extern std::unordered_map<int, ENetPeer*>idToPeer;
	extern std::unordered_map<int,Character*> characters;
	extern std::unique_ptr<Scene> currentScene;
	void Update();
	void ChangeScene(int SceneId);
	Texture2D GetTexture(char texture);
}


