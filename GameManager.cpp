#include "GameManager.h"
#include "global.h"
#include "Character.h"
#include "networking.h"
#include <iostream>
#include <unordered_map>

int GameManager::myId=1;
const char* labels[3] = {"Play","Settings","Quit"};
std::unique_ptr<Scene> GameManager::currentScene = nullptr;
std::unordered_map<int,Character*>GameManager::characters;
std::unordered_map<int, ENetPeer*>GameManager::idToPeer;

void MainMenu::Deinitialize() {
	for (Button* b : Button::buttons)
		delete b;
	Button::buttons.clear();
}

void GameManager::ChangeScene(int SceneId) {
	switch (SceneId) {
	case MAIN_MENU:
		BackgroundColor = BLUE;
		GameManager::currentScene = std::make_unique<MainMenu>();
		currentScene->Initialize();
		break;
	case WAITING_LOBBY:
		BackgroundColor = BLACK;
		GameManager::currentScene->Deinitialize();
		GameManager::currentScene = std::make_unique<WaitingLobby>();
		GameManager::currentScene->Initialize();
		break;
	default:
		std::cout << "nu s-a introdus bine SceneId" << std::endl;
		break;
	}
		
}

void MainMenu::Initialize(){
	int offset = 130;
	for (int i = -1; i < 2;i++) {
		int posY = height / 2 - 50 + offset * i;
		new Button(width / 2 - 150,posY, 300, 100, BLACK, labels[i+1],30);
	}

}
void MainMenu::Update(){
	for (int i = 0;i<Button::buttons.size();i++)
		Button::buttons[i]->Update();
}

WaitingLobby& WaitingLobby::GetWaitingLobby() {
	static WaitingLobby waitingLobby;
	return waitingLobby;
}

void WaitingLobby::Initialize() {
	if (Server::GetServer() != nullptr) {
		GameManager::myId = 0;
		Character* character = new Character(GameManager::GetTexture('d'), 0);
		SendUpdatePacket(GameManager::idToPeer[GameManager::myId], ++Networking::playerId);
	}
	else {
		Character* character = new Character(GameManager::GetTexture('d'),GameManager::myId);
		SendUpdatePacket(GameManager::idToPeer[GameManager::myId],++Networking::playerId);
	}
}

void WaitingLobby::Update() {
	DrawMap();
	for (auto& character : GameManager::characters) {
		if(character.second)
			character.second->DrawCharacter();
	}
	GameManager::characters[GameManager::myId]->Update(GameManager::idToPeer[GameManager::myId]);
}

void WaitingLobby::Deinitialize() {

}

void GameManager::Update() {
	if (currentScene == nullptr) {
		std::cout << "currentScene is null" << std::endl;
		return;
	}
	currentScene->Update();
	if (Server::GetServer() != nullptr) {
		Server::GetServerInstance().Update();
	}
	if(Networking::clients[GameManager::myId] != nullptr)
		Networking::clients[GameManager::myId]->Update();
	if (IsKeyPressed(KEY_SPACE)) {
		std::cout << "characters size: " << GameManager::characters.size() << "\n";
		//for(auto & [key,value] : GameManager::characters)
			//std::cout<<
	}
}

Texture2D GameManager::GetTexture(char texture) {
	const char* textures[10] = { "assets/character1.png" };
	int textureId = 0;
	switch (texture) {
	case 'd':
		textureId = 0;
		break;
	default:
		std::cout << "problem loading a texture" << std::endl;
		return{};
	}
	return LoadTexture(textures[textureId]);
}