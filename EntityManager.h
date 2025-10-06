#pragma once

#include "PlayerComp.h"
#include "Chunker.h"

class EntityManager {
	friend class Chunker;
private:
	static xorshiftr128plus_state seed;

	static void updateStickfigures(const float& dt);
	static void updatePlayers(const float& dt);

public:
	inline static std::map<std::string, std::shared_ptr<Player>> players;
	inline static std::shared_ptr<PlayerComp> playerComp;

	inline static std::vector<std::shared_ptr<Stickfigure>> stickfigures;
	inline static std::vector<std::shared_ptr<ModifierComponent>> entityModifiers;

	static void init(sf::Texture& texture);
	static void initNewPlayer(std::string playerName, float x, float y, sf::Texture& texture_sheet);
	static void initPlayerComponent(std::string playerName, std::map<std::string, int>& keybinds);

	static void destroyPlayers();
	static void cleanup();

	static void switchPlayer(std::string newPlayerName);

	static void addEntity(std::shared_ptr<Stickfigure> stickfigure, std::shared_ptr<ModifierComponent> modifier);
	static void removeStickfigure(long id);

	static void update(const float& dt);
	static void render(sf::RenderTarget* target);
};