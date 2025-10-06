#include "stdafx.h"
#include "PlayerComp.h"

PlayerComp::PlayerComp(std::shared_ptr<Player> player, std::map<std::string, int>& keybinds) : keybinds(keybinds), currentPlayer(player) {
	//this->currentPlayer = player;
}

PlayerComp::~PlayerComp() {
	this->currentPlayer.reset();
}

void PlayerComp::switchPlayer(std::shared_ptr<Player> newPlayer) {
	this->currentPlayer.reset();
	this->currentPlayer = newPlayer;
}

void PlayerComp::update(const sf::Vector2f& mousePos, const float& dt) {
	bool pressed = false;
	MoveState movement = INVALID_MOVEMENT;

	if (InputManager::returnKeyAction(sf::Keyboard::Key(this->keybinds.at("MOVE_LEFT"))) == INPUT_HELD ||
		InputManager::returnKeyAction(sf::Keyboard::Key(this->keybinds.at("MOVE_LEFT"))) == INPUT_PRESSED ||
		InputManager::returnKeyAction(sf::Keyboard::Key(this->keybinds.at("MOVE_RIGHT"))) == INPUT_HELD ||
		InputManager::returnKeyAction(sf::Keyboard::Key(this->keybinds.at("MOVE_RIGHT"))) == INPUT_PRESSED)
		pressed = true;

	if (pressed == false) {
		movement = IDLE;
		//std::cout << "IDLE" << "\n";
	}

	if (InputManager::returnKeyAction(sf::Keyboard::Key(this->keybinds.at("MOVE_LEFT"))) == INPUT_PRESSED)
	{
		movement = MOVING_LEFT;
	}
	
	if (InputManager::returnKeyAction(sf::Keyboard::Key(this->keybinds.at("MOVE_RIGHT"))) == INPUT_PRESSED)
	{
		movement = MOVING_RIGHT;
	}

	//std::cout << movement << "\n";

	if (movement != INVALID_MOVEMENT)
		this->currentPlayer->setupMovement(movement);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key(this->keybinds.at("MOVE_LEFT"))))
		this->currentPlayer->move(-1.0f, 0.0f, dt);
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key(this->keybinds.at("MOVE_RIGHT"))))
		this->currentPlayer->move(1.0f, 0.0f, dt);
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key(this->keybinds.at("MOVE_UP"))))
		this->currentPlayer->move(0.0f, -1.0f, dt);
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key(this->keybinds.at("MOVE_DOWN"))))
		this->currentPlayer->move(0.0f, 1.0f, dt);

	//this->currentPlayer->moveComp->update(dt);
}