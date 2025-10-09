#include "stdafx.h"
#include "TweenComp.h"

TweenComp::TweenComp()
{
	this->paused = false;
}

TweenComp::~TweenComp()
{
	this->clearQueue();
}

const uint64_t TweenComp::addToQueue(std::string propertyName, uint64_t ownerId, uint64_t priority, float valueToTween, float finalValue, EasingType easeType, EasingStyle easeStyle)
{
    uint64_t id = Randomizer::getRandomNumber();

	tweenQueue.push(
		std::shared_ptr<TweenQueueEntry>(
			new TweenQueueEntry(
				propertyName,
				ownerId,
				id,
				priority,
				easeType,
				easeStyle,
				valueToTween,
				finalValue,
				LOOP,
				-1
			)
		)
	);

	return id;
}

void TweenComp::playQueue(const float& dt)
{
	// check if queue is empty
	if (this->tweenQueue.empty())
		return;

	// check if queue is paused
	if (this->paused == true)
		return;

	if (this->tweenQueue.top()->done != true)
	{
		// top animation hasn't finished/started, play it
		this->tweenQueue.top()->play(dt);
	}
	else
	{
		// top animation has finished, remove it
		tweenQueue.pop();
	}
}

void TweenComp::clearQueue()
{
	while (!this->tweenQueue.empty())
	{
		this->tweenQueue.pop();
	}
}

void TweenComp::pause()
{
	this->paused = true;
}

void TweenComp::unpause()
{
	this->paused = false;
}
