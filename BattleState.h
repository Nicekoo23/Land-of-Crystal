#pragma once

#include "State.h"
#include "PauseMenu.h"
#include "Gui.h"
#include "TileMap.h"
#include "BattleEntity.h"
#include "TweenComp.h"
#include "Queue.h"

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

constexpr int MAX_PLAYERS = 2;

class BattleUI
{
	friend class BattleState;
private:
	class OptionList
	{
	public:
		std::unordered_map<std::string, gui::TextFrame> options;
		bool disabled = false;

		void update(const float& dt, const sf::Vector2f& mousePos)
		{
			if (!disabled)
				for (auto itr : options)
					itr.second.update(mousePos);
		}
		void render(gui::GuiRenderer& target)
		{
			if (!disabled)
				for (auto itr : options)
					itr.second.render(target);
		}
	};
	sf::Font font;

	std::map<std::string, sf::Texture> textures;
	std::array<std::vector<Ability>, MAX_PLAYERS> player_abilities;

	ActionQueue turn_independent_queue;
	ActionQueue turn_dependent_queue;

	gui::GuiManager gui_manager;

	sf::Vector2f mousePos;

	void updateTurnDependentQueue(std::function<BattleEntity*(std::string name)> getBattleEntity);

	void initResources();
	void initGui();

	void onEnemyTurnStart();
	void onPlayerTurnStart();
	void onTurn();

public:
	BattleUI();
	~BattleUI();

	void init(const std::array<std::vector<Ability>, MAX_PLAYERS> player_abilities);

	void addAttackOption(std::string name);
	void addItemOption(std::string name);
	void addMagicOption(std::string name);

	void update(const sf::Vector2f& mousePos, const float& dt, std::function<BattleEntity*(std::string name)> getBattleEntity);
	void render(sf::RenderTarget& target);
};


class BattleState : public State {
	friend class ActionQueue;
private:
	sf::Font                                          font;
	//sf::Text cursorText;
	PauseMenu*                                        pmenu;

	BattleUI                                          ui;
	gui::GuiManager									  gui_manager;
	gui2::GuiLib                                      guiLib;

	std::vector<std::pair<std::string, BattlePlayer>> players;
	std::vector<std::pair<std::string, BattleEntity>> enemies;

	ClockComp                                         clock;

	TurnInfo turn_status =                            TURN_UNSTARTED;
	TurnType first_turn =                             TURN_UNDECIDED;
	TurnType second_turn =                            TURN_UNDECIDED;
	int turn_count =                                  0;
	bool readyForTurn =								  false;

	int selectedPlayer{};

	sf::View*                                         stateView;

	std::unique_ptr<ActionQueue>                      turn_queue;
	std::unique_ptr<ActionQueue>                      multi_turn_queue;

	std::vector<Ability> plr_1 = {
		{ 1, "Single Shot", "Fires a single projectile of magic" },
		{ 2, "Duo Shot", "Fires two projectiles of magic" },
		{ 3, "Tri Shot", "Fires three projectiles of magic" },
		{ 4, "Quad Shot", "Fires four projectiles of magic" },
		{ 5, "Telekinesis", "Deon's Telekinesis but better" },
	};
	std::vector<Ability> plr_2 = {
		{ 1, "Slash", "Fires an arc that damages armor" },
		{ 2, "World Destroying Attack", "Destroys the direction entirely" },
		{ 3, "Cocoon", "Spin the silky thread of chrysalism" },
	};
	std::vector<Ability> plr_3 = {
		{ 1, "Void", "Channels Energy from the void" },
		{ 2, "Purple Slash", "Millions of purple slashes" },
		{ 3, "Domain of the Void", "Void Dimension" },
		{ 4, "Six Seven", "Better left untouched" },
	};
	std::vector<Ability> plr_4 = {
		{ 1, "Red Flash", "Destroys the entire direction" },
		{ 2, "Oculus", "Summons Oculus for 10 turns" },
		{ 3, "Direction Destroyer", "Also destroys the entire direction" },
		{ 4, "Hyperbeam", "Fires a planet-shattering beam" },
		{ 5, "Hellfire burst", "Bursts of Hellfire pervade the region in the screams of Hell" },
		{ 6, "Visionary Armor", "Armor of Future Sight" },
		{ 7, "Hyperorb", "Orbs fired at 80 times per second" },
		{ 8, "Warping", "Warp from one point to another" },
		{ 9, "Red Dimension", "A Domain overflowing with hues of scarlet and blood" },
		{ 10, "Telekinesis", "Quickly tears opponents, lasts 3 turns" },
		{ 11, "Second Form", "The Cocoon tears as wings of Judgement flutter out" },
	};
	std::array<std::vector<Ability>, MAX_PLAYERS> player_abilities = {
		plr_3,
		plr_4
	};

	sf::RectangleShape bg1;
	sf::RectangleShape bg2;

	const TurnType getTurnType() const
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

	void updateAbilityMenu();
	void incrementPlayerSelection();

public:
	BattleState(StateData* stateData, sf::Font& font);
	virtual ~BattleState();

	BattleEntity* getBattleEntity(std::string name)
	{ 
		BattleEntity* chosen_entity = nullptr;

		for (auto& entity : players)
		{
			if (entity.first == name)
				chosen_entity = &entity.second;
		}

		if (chosen_entity == nullptr)
		{
			for (auto& entity : this->enemies)
			{
				if (entity.first == name)
					chosen_entity = &entity.second;
			}
		}

		return chosen_entity;
	}

	void updateInput(const float& dt);
	void updateGui();
	void updatePauseMenuButtons(const float& dt);

	void updateTurns();

	void update(const float& dt);

	void renderGui(sf::RenderTarget& target);
	void render(sf::RenderTarget* target = NULL);
};