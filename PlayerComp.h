#pragma once

#include "Player.h"

class PlayerComp {
	friend class EntityManager;
private:
	std::shared_ptr<Player> currentPlayer;
	std::map<std::string, int>& keybinds;

	void switchPlayer(std::shared_ptr<Player> newPlayer);
public:
	PlayerComp(std::shared_ptr<Player> player, std::map<std::string, int>& keybinds);
	~PlayerComp();

	void update(const sf::Vector2f& mousePos, const float& dt = 0);
};