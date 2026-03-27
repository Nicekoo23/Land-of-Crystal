#pragma once

#include "State.h"
#include "PauseMenu.h"
#include "Gui.h"
#include "TileMap.h"
#include "BattleEntity.h"
#include "TweenComp.h"
#include "BattleUI.h"

enum BattleInfo {
	BATTLE_START,
	BATTLE_ONGOING,
	BATTLE_END,
};

enum TurnInfo {
	TURN_UNSTARTED,
	TURN_STARTED,
	TURN_ENDED,
};

enum TurnType {
	TURN_UNDECIDED,
	TURN_PLAYER,
	TURN_ENEMY
};


class BattleState : public State {
	friend class ActionQueue;
private:
	sf::Font font;
	//sf::Text cursorText;
	PauseMenu* pmenu;

	BattleUI ui;
	gui::GuiManager gui_manager;

	std::unordered_map<std::string, std::shared_ptr<BattlePlayer>> players;
	std::unordered_map<std::string, std::shared_ptr<BattleEntity>> enemies;

	ClockComp clock;

	TurnInfo turn_status = TURN_UNSTARTED;
	TurnType first_turn = TURN_UNDECIDED;
	TurnType second_turn = TURN_UNDECIDED;
	int turn_count = 0;

	sf::View* stateView;

	std::unique_ptr<ActionQueue> turn_queue;
	std::unique_ptr<ActionQueue> multi_turn_queue;

	//std::shared_ptr<TweenComp> tweenComp;
	std::vector<Ability> plr_1 = {
		{ 1, "Single Shot", "Fires a single projectile of magic" },
		{ 2, "Duo Shot", "Fires two projectiles of magic" },
		{ 3, "Tri Shot", "Fires three projectiles of magic" },
	};

	std::vector<Ability> plr_2 = {
		{ 1, "Slash", "Fires an arc that damages armor" },
		{ 2, "World Destroying Attack", "Destroys the direction entirely" },
		{ 3, "Cocoon", "Spin the silky thread of chrysalism" },
	};

	std::array<std::vector<Ability>, 2> player_abilities = {
		plr_1,
		plr_2
	};

	[[nodiscard]] const TurnType getTurnType() const
	{
		if (this->turn_count % 2 == 0)
			return second_turn;
		else
			return first_turn;
	}

	void initVariables();
	void initBackground();
	void initFonts();
	void initText();
	void initKeybinds();
	void initTextures();
	void initPauseMenu();
	void initGui();

	void initActionQueue();
	void initTurn();

	void addPlayers();
	void addEnemies(sf::Texture& enemyTexture);

	void playerTurn();
	void enemyTurn();

	//void performTurn();

public:
	BattleState(StateData* stateData, sf::Font& font);
	virtual ~BattleState();

	[[nodiscard]] std::shared_ptr<BattleEntity> getBattleEntity(std::string name)
	{ 
		if (this->players.find(name) != this->players.end())
			return this->players[name];
		else if (this->enemies.find(name) != this->enemies.end())
			return this->enemies[name];
		else
			return nullptr;
	}

	void updateInput(const float& dt);
	void updateGui();
	void updatePauseMenuButtons(const float& dt);

	void updateTurns();

	void update(const float& dt);

	void renderGui(sf::RenderTarget& target);
	void render(sf::RenderTarget* target = NULL);
};