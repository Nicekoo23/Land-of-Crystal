#pragma once

#include "BattleEntity.h"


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

enum ShakeDirection {
	SHAKE_LEFT,
	SHAKE_RIGHT
};


class ActionCommand {
	friend class ActionQueue;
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
	virtual void startExecution(BattleEntity* caster, BattleEntity* target) = 0;
	virtual void onRemove(BattleEntity* caster, BattleEntity* target) {};
};

class DelayCommand : public ActionCommand
{
protected:
	ClockComp clockComp;
	float delayAmount;
public:
	// delay_amount in milliseconds (1000.f = 1 second)
	DelayCommand(bool haltQueue, std::string casterName, std::string targetName, float delay_amount);

	void startExecution(BattleEntity* caster, BattleEntity* target);
};

class AnimationCommand : public ActionCommand {
protected:
	uint64_t animQueueId;
	std::string animName;

public:
	AnimationCommand(bool haltQueue, std::string casterName, std::string targetName, std::string animName);

	void startExecution(BattleEntity* caster, BattleEntity* target);
};

class TweenCommand : public ActionCommand {

};

class ShakeCommand : public ActionCommand
{
protected:
	uint64_t twnQueueId;
	sf::Vector2f shake_intensity;
	sf::Vector2f start_pos;
	float time;
	ShakeDirection dir;
public:
	// time in milliseconds (1000.f = 1 second)
	ShakeCommand(bool haltQueue, std::string casterName, std::string targetName, sf::Vector2f start_pos, sf::Vector2f shake_intensity, ShakeDirection dir, float time);

	void startExecution(BattleEntity* caster, BattleEntity* target);
	void onRemove(BattleEntity* caster, BattleEntity* target);
};

class DamageDisplayCommand : public ActionCommand
{
protected:
	std::string labelName = "";
	float damage = 0.f;
	ClockComp clcCmp;

	sf::Font& font;
public:
	DamageDisplayCommand(bool haltQueue, std::string casterName, std::string targetName, sf::Font& font, float damage);

	void startExecution(BattleEntity* caster, BattleEntity* target);
};

// Command that waits for the Gui to finish before proceeding with the rest of the queue
class GuiWaitCommand : public ActionCommand
{
protected:
	std::function<bool()> gui_queue_query_Func;
public:
	GuiWaitCommand(bool haltQueue, std::string casterName, std::string targetName, std::function<bool()> queryFunc);

	void startExecution(BattleEntity* caster, BattleEntity* target);
};

class AttackCommand : public ActionCommand
{
protected:
	float damage = 0.f;
public:

	// pass the entity and target names
	AttackCommand(bool haltQueue, std::string casterName, std::string targetName, float rawDamage);

	// pass the mutable entity and target during execution, provided by ActionQueue and in turn, BattleState
	void startExecution(BattleEntity* caster, BattleEntity* target);
};

class RegenCommand : public ActionCommand
{

};


class ActionQueue
{
private:
	std::deque<std::shared_ptr<ActionCommand>> commands;

	ActionQueueInfo queueInfo = QUEUE_EXECUTION_UNSTARTED;
public:
	ActionQueue();
	~ActionQueue();

	[[nodiscard]] ActionQueueInfo getQueueInfo() const { return this->queueInfo; }

	void pushIntoQueue(std::shared_ptr<ActionCommand> command);

	void executeQueue(std::function<BattleEntity*(std::string name)> getBattleEntity);
	void clearQueue();
};