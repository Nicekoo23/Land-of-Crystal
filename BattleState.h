#pragma once

#include "GUIManager.h"
#include "State.h"
#include "PauseMenu.h"
#include "Gui.h"
#include "TileMap.h"
#include "BattleEntity.h"
#include "TweenComp.h"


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

enum CommandInfo {
	COMMAND_EXECUTE_UNSTARTED = 0,
	COMMAND_EXECUTE_STARTED,
	COMMAND_EXECUTE_FINISHED,
};

enum ActionQueueInfo {
	QUEUE_EXECUTION_UNSTARTED = 0,
	QUEUE_EXECUTION_STARTED,
	QUEUE_EXECUTION_FINISHED,
};


class ActionCommand {
protected:
	CommandInfo execution_info;

	std::string casterName;
	std::string targetName;

	bool haltQueue = false;

public:
	virtual ~ActionCommand();

	[[nodiscard]] CommandInfo getExecutionInfo() const { return this->execution_info; }
	[[nodiscard]] const std::string getCasterName() const { return this->casterName; }
	[[nodiscard]] const std::string getTargetName() const { return this->targetName; }

	// pass the entity and target names
	ActionCommand(bool haltQueue, std::string casterName, std::string targetName);

	// pass the mutable entity and target during execution, provided by ActionQueue and in turn, BattleState
	virtual void startExecution(std::shared_ptr<BattleEntity> caster, std::shared_ptr<BattleEntity> target) = 0;
};

class DelayCommand : public ActionCommand
{
protected:
	ClockComp clockComp;
	float delayAmount;
public:
	DelayCommand(bool haltQueue, std::string casterName, std::string targetName, float delay_amount);

	void startExecution(std::shared_ptr<BattleEntity> caster, std::shared_ptr<BattleEntity> target);
};

class AnimationCommand : public ActionCommand {
protected:
	uint64_t animQueueId;
	std::string animName;

public:
	AnimationCommand(bool haltQueue, std::string casterName, std::string targetName, std::string animName);

	void startExecution(std::shared_ptr<BattleEntity> caster, std::shared_ptr<BattleEntity> target);
};

class AttackCommand : public ActionCommand {
protected:
	float damage = 0.f;
public:

	// pass the entity and target names
	AttackCommand(bool haltQueue, std::string casterName, std::string targetName, float rawDamage);

	// pass the mutable entity and target during execution, provided by ActionQueue and in turn, BattleState
	void startExecution(std::shared_ptr<BattleEntity> caster, std::shared_ptr<BattleEntity> target);
};




class ActionQueue {
private:
	std::deque<std::shared_ptr<ActionCommand>> commands;

	ActionQueueInfo queueInfo = QUEUE_EXECUTION_UNSTARTED;
public:
	ActionQueue();
	~ActionQueue();

	[[nodiscard]] ActionQueueInfo getQueueInfo() const { return this->queueInfo; }

	void pushIntoQueue(std::shared_ptr<ActionCommand> command);

	void executeQueue(std::function<std::shared_ptr<BattleEntity>(std::string name)> getBattleEntity);
	void clearQueue();
};




class BattleState : public State {
	friend class ActionQueue;
private:
	sf::Font font;
	sf::Text cursorText;
	PauseMenu* pmenu;

	gui::GuiManager gui_manager;

	std::unordered_map<std::string, std::shared_ptr<BattlePlayer>> players;
	std::unordered_map<std::string, std::shared_ptr<BattleEntity>> enemies;

	ClockComp clock;

	TurnInfo turn_status = TURN_UNSTARTED;

	TurnType first_turn = TURN_UNDECIDED;
	TurnType second_turn = TURN_UNDECIDED;

	int turn_count = 0;

	std::shared_ptr<ActionQueue> action_queue;

	//std::shared_ptr<TweenComp> tweenComp;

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