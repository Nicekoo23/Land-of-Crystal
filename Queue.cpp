#include "stdafx.h"
#include "Queue.h"

ActionCommand::~ActionCommand()
{

}

ActionCommand::ActionCommand(bool haltQueue, std::string casterName, std::string targetName)
{
	this->execution_info = COMMAND_EXECUTE_UNSTARTED;

	this->casterName = casterName;
	this->targetName = targetName;

	this->haltQueue = haltQueue;
}


DelayCommand::DelayCommand(bool haltQueue, std::string casterName, std::string targetName, float delay_amount) : ActionCommand(haltQueue, casterName, targetName)
{
	this->clockComp = ClockComp();
	this->delayAmount = delay_amount;
}

void DelayCommand::startExecution(BattleEntity* caster, BattleEntity* target)
{
	if (this->execution_info == COMMAND_EXECUTE_UNSTARTED)
	{
		this->clockComp.takeTimeStamp();
		this->execution_info = COMMAND_EXECUTE_STARTED;
	}

	if (this->clockComp.getElapsedTimeSinceStamp() >= this->delayAmount)
	{
		this->execution_info = COMMAND_EXECUTE_FINISHED;
	}
}

AnimationCommand::AnimationCommand(bool haltQueue, std::string casterName, std::string targetName, std::string animName) : ActionCommand(haltQueue, casterName, targetName)
{
	this->animQueueId = 0;
	this->animName = animName;
}

void AnimationCommand::startExecution(BattleEntity* caster, BattleEntity* target)
{
	//std::cout << "EXECUTION INFO : " << this->execution_info << "\n";
	//std::cout << "ANIM ID : " << this->animQueueId << "\n";

	if (this->execution_info == COMMAND_EXECUTE_UNSTARTED)
	{
		caster->animComp.clearQueue();

		//std::cout << "ADDING" << "\n";
		this->animQueueId = caster->animComp.addToQueue(this->animName, true, PLAY_ONCE);
		//std::cout << "ANIM_ID = " << animQueueId << "\n";
		this->execution_info = COMMAND_EXECUTE_STARTED;
	}

	//std::cout << caster->animComp.isDone(this->animQueueId) << " : DONE STATUS" << "\n";

	// If command is meant to halt/delay the queue until it finishes, it checks if the animation has finished playing before ending execution
	// else it finishes execution without waiting for animation to finish playing
	if (this->haltQueue == true)
	{
		if (caster->animComp.isDone(this->animQueueId) == true)
		{
			std::cout << "DONE!!\n";
			this->execution_info = COMMAND_EXECUTE_FINISHED;
		}
	}
	else
	{
		this->execution_info = COMMAND_EXECUTE_FINISHED;
	}
}

ShakeCommand::ShakeCommand(bool haltQueue, std::string casterName, std::string targetName, sf::Vector2f shake_intensity, ShakeDirection dir, float time)
	: ActionCommand(haltQueue, casterName, targetName)
{
	this->twnQueueId = 0;
	this->shake_intensity = shake_intensity;
	this->time = time;
	this->dir = dir;
}

void ShakeCommand::startExecution(BattleEntity* caster, BattleEntity* target)
{
	if (this->execution_info == COMMAND_EXECUTE_UNSTARTED)
	{
		sf::Vector2f pos = target->getPosition();
		sf::Vector2f pos1 = pos + shake_intensity;
		sf::Vector2f pos2 = pos - shake_intensity;

		target->twnComp.clearQueue();

		std::cout << "TWN ADDING" << "\n";

		auto func = std::bind(&BattleEntity::transformTwn, target,
			std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5);

		if (dir == SHAKE_RIGHT)
		{
			this->twnQueueId = target->twnComp.createTransformBatch(
				func,
				234325262244,
				3,
				{
					pos, {1,1}, sf::Color::White,
					pos1, {1,1}, sf::Color::White
				},
				time,
				EASING_LINEAR_IN_OUT,
				PLAY_ONCE
			);

			this->twnQueueId = target->twnComp.createTransformBatch(
				func,
				234325262264,
				1,
				{
					pos1, {1,1}, sf::Color::White,
					pos2, {1,1}, sf::Color::White
				},
				time,
				EASING_LINEAR_IN_OUT,
				PLAY_ONCE
			);

			this->twnQueueId = target->twnComp.createTransformBatch(
				func,
				234325262264,
				1,
				{
					pos2, {1,1}, sf::Color::White,
					pos, {1,1}, sf::Color::White
				},
				time,
				EASING_LINEAR_IN_OUT,
				PLAY_ONCE
			);
		}
		else if (dir == SHAKE_LEFT)
		{
			this->twnQueueId = target->twnComp.createTransformBatch(
				func,
				234325262244,
				3,
				{
					pos, {1,1}, sf::Color::White,
					pos2, {1,1}, sf::Color::White
				},
				time,
				EASING_LINEAR_IN_OUT,
				PLAY_ONCE
			);

			this->twnQueueId = target->twnComp.createTransformBatch(
				func,
				234325262264,
				1,
				{
					pos2, {1,1}, sf::Color::White,
					pos1, {1,1}, sf::Color::White
				},
				time,
				EASING_LINEAR_IN_OUT,
				PLAY_ONCE
			);

			this->twnQueueId = target->twnComp.createTransformBatch(
				func,
				234325262264,
				1,
				{
					pos1, {1,1}, sf::Color::White,
					pos, {1,1}, sf::Color::White
				},
				time,
				EASING_LINEAR_IN_OUT,
				PLAY_ONCE
			);
		}

		//std::cout << pos.x << " POS_BEFORE\n";

		this->execution_info = COMMAND_EXECUTE_STARTED;
	}

	if (this->haltQueue == true)
	{
		if (target->twnComp.isBatchPlayed(234325262264))
		{
			std::cout << "TWN DONE!!\n";
			//std::cout << target->getPosition().x << " POS_AFTER\n";
			this->execution_info = COMMAND_EXECUTE_FINISHED;
		}
	}
	else
	{
		this->execution_info = COMMAND_EXECUTE_FINISHED;
	}

}

void ShakeCommand::onRemove(BattleEntity* caster, BattleEntity* target)
{
	target->twnComp.skipToEndAndFinish();
}

AttackCommand::AttackCommand(bool haltQueue, std::string casterName, std::string targetName, float rawDamage) : ActionCommand(haltQueue, casterName, targetName)
{
	this->damage = rawDamage;
}

void AttackCommand::startExecution(BattleEntity* caster, BattleEntity* target)
{
	this->execution_info = COMMAND_EXECUTE_STARTED;

	//std::cout << "DAMAGE EXECUTION : " << this->damage << "\n";
	target->takeDamage(this->damage);

	this->execution_info = COMMAND_EXECUTE_FINISHED;
}


ActionQueue::ActionQueue()
{

}

ActionQueue::~ActionQueue()
{
	this->clearQueue();
}

void ActionQueue::pushIntoQueue(std::shared_ptr<ActionCommand> command)
{
	this->commands.push_back(command);
}

void ActionQueue::executeQueue(std::function<BattleEntity*(std::string name)> getBattleEntity)
{
	//std::cout << "EMPTY : " << this->commands.size() << "\n";

	// Check if Queue is empty
	if (this->commands.empty() == true)
	{
		this->queueInfo = QUEUE_EXECUTION_FINISHED;

		// nothing to execute
		return;
	}
	else
	{
		this->queueInfo = QUEUE_EXECUTION_STARTED;
	}

	//std::cout << "EXECUTION INFO : " << this->commands.front()->getExecutionInfo() << "\n";

	// Check status of Command
	if (this->commands.front()->getExecutionInfo() == COMMAND_EXECUTE_UNSTARTED)
	{
		// Command not executed, execute command
		// check for existence
		if (getBattleEntity(this->commands.front()->getCasterName()) != nullptr &&
			getBattleEntity(this->commands.front()->getTargetName()) != nullptr)
		{
			// caster and target exist, start execution of command
			this->commands.front()->startExecution(
				getBattleEntity(this->commands.front()->getCasterName()),
				getBattleEntity(this->commands.front()->getTargetName())
			);
		}
		else
		{
			// either caster or target doesn't exist, remove this command

			std::cout << "Caster or Target, or both, doesn't exist\n";

			this->commands.front().reset();
			this->commands.pop_front();
		}
	}
	else if (this->commands.front()->getExecutionInfo() == COMMAND_EXECUTE_STARTED)
	{
		// execution has started, call run method 
		this->commands.front()->startExecution(
			getBattleEntity(this->commands.front()->getCasterName()),
			getBattleEntity(this->commands.front()->getTargetName())
		);
	}

	if (this->commands.front()->getExecutionInfo() == COMMAND_EXECUTE_FINISHED)
	{
		//std::cout << "FINISHED" << "\n";
		// Command has finished execution, remove command and proceed to next command
		this->commands.front().reset();
		this->commands.pop_front();
	}

	// check if queue is empty, if empty, Queue Execution has finished
	if (this->commands.empty() == true)
	{
		std::cout << "execution ends" << "\n";
		this->queueInfo = QUEUE_EXECUTION_FINISHED;
	}
}

void ActionQueue::clearQueue()
{
	for (auto command : this->commands)
	{
		command.reset();
	}

	this->commands.clear();
}