#include "stdafx.h"
#include "TweenComp.h"

twn::TweenComp::TweenComp()
{
	this->paused = false;
}

twn::TweenComp::~TweenComp()
{
	this->clearQueue();
}

const uint64_t twn::TweenComp::createTween(uint64_t ownerId, property_vector start_values, property_vector target_values, uint64_t priority, EasingStyle easeStyle, float duration, PlayType playType, int repeatTimes)
{
	uint64_t id = Randomizer::getRandomNumber();

	auto twn = TweenExecutor(
		ownerId,
		id,
		start_values,
		target_values,
		priority,
		easeStyle,
		duration,
		playType,
		repeatTimes
	);

	tweenQueue.push_back(twn);

	return id;
}

void twn::TweenComp::playQueue(const float& dt)
{
	// check if queue is empty
	if (this->tweenQueue.empty())
		return;

	// check if queue is paused
	if (this->paused == true)
		return;

	if (this->tweenQueue.front().done != true)
	{
		// top animation hasn't finished/started, play it
		this->tweenQueue.front().play(dt);
	}
	else
	{
		// top animation has finished, remove it
		tweenQueue.pop_front();
	}
}

void twn::TweenComp::clearQueue()
{
	while (!this->tweenQueue.empty())
	{
		this->tweenQueue.front().reset();
		this->tweenQueue.pop_front();
	}
}

void twn::TweenComp::pause()
{
	this->paused = true;
}

void twn::TweenComp::unpause()
{
	this->paused = false;
}

void twn::TweenComp::skipToEndAndFinish()
{
	if (this->tweenQueue.empty())
		return;

	while (!this->tweenQueue.empty()) {
		this->tweenQueue.front().reset();
		this->tweenQueue.pop_back();
	}
}
