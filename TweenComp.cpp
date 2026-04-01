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

const uint64_t twn::TweenComp::createTransformBatch(
	std::function<void(std::string, float, float, float, float)> callable, 
	uint64_t ownerId, 
	uint64_t priority, 
	TransformTwnInf info, 
	float duration, EasingStyle easeStyle, 
	PlayType playType, int repeatTimes)
{
	uint64_t id = Randomizer::getRandomNumber();

	auto pos_twn = new Vector2f_Tween_Entry(
		"Reposition",
		callable,
		info.startPos,
		info.endPos
	);

	auto size_twn = new Vector2f_Tween_Entry(
		"Resize",
		callable,
		info.startSize,
		info.endSize
	);

	auto color_twn = new Color_Tween_Entry(
		"Recolor",
		callable,
		info.startColor,
		info.endColor
	);

	auto batch = std::shared_ptr<TweenBatch>(
		new TweenBatch(
			ownerId,
			id,
			priority,
			easeStyle,
			duration,
			playType,
			repeatTimes
		)
		);

	batch->addTweenEntry(size_twn);
	batch->addTweenEntry(pos_twn);
	batch->addTweenEntry(color_twn);

	tweenQueue.push(batch);

	return id;
}

/*const uint64_t twn::TweenComp::addGenericTweenToQueue(
	std::string propertyName, uint64_t ownerId, 
	std::function<void(float, float, float, float)> callable, 
	uint64_t priority, 
	float valueToTween, float finalValue, 
	float duration, EasingStyle easeStyle,
	PlayType playType, int repeatTimes)
{
    uint64_t id = Randomizer::getRandomNumber();

	tweenQueue.push(
		std::shared_ptr<Generic_Tween_Entry>(
			new Generic_Tween_Entry(
				propertyName,
				ownerId,
				id,
				callable,
				priority,
				easeStyle,
				valueToTween,
				finalValue,
				duration,
				playType,
				repeatTimes
			)
		)
	);

	return id;
}

const uint64_t twn::TweenComp::addVector2fTweenToQueue(
	std::string propertyName, uint64_t ownerId, 
	std::function<void(float, float, float, float)> callable, 
	uint64_t priority, 
	sf::Vector2f valueToTween, sf::Vector2f finalValue, 
	float duration, EasingStyle easeStyle,
	PlayType playType, int repeatTimes)
{
	uint64_t id = Randomizer::getRandomNumber();

	tweenQueue.push(
		std::shared_ptr<Vector2f_Tween_Entry>(
			new Vector2f_Tween_Entry(
				propertyName,
				ownerId,
				id,
				callable,
				priority,
				easeStyle,
				valueToTween,
				finalValue,
				duration,
				playType,
				repeatTimes
			)
			)
	);

	return id;
}

const uint64_t twn::TweenComp::addVector3fTweenToQueue(
	std::string propertyName, uint64_t ownerId, 
	std::function<void(float, float, float, float)> callable, 
	uint64_t priority, 
	sf::Vector3f valueToTween, sf::Vector3f finalValue, 
	float duration, EasingStyle easeStyle,
	PlayType playType, int repeatTimes)
{
	uint64_t id = Randomizer::getRandomNumber();

	tweenQueue.push(
		std::shared_ptr<Vector3f_Tween_Entry>(
			new Vector3f_Tween_Entry(
				propertyName,
				ownerId,
				id,
				callable,
				priority,
				easeStyle,
				valueToTween,
				finalValue,
				duration,
				playType,
				repeatTimes
			)
			)
	);

	return id;
}

const uint64_t twn::TweenComp::addColorTweenToQueue(
	std::string propertyName, uint64_t ownerId, 
	std::function<void(float, float, float, float)> callable, 
	uint64_t priority, 
	sf::Color valueToTween, sf::Color finalValue, 
	float duration, EasingStyle easeStyle,
	PlayType playType, int repeatTimes)
{
	uint64_t id = Randomizer::getRandomNumber();

	tweenQueue.push(
		std::shared_ptr<Color_Tween_Entry>(
			new Color_Tween_Entry(
				propertyName,
				ownerId,
				id,
				callable,
				priority,
				easeStyle,
				valueToTween,
				finalValue,
				duration,
				playType,
				repeatTimes
			)
			)
	);

	return id;
}*/


void twn::TweenComp::playQueue(const float& dt)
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

void twn::TweenComp::clearQueue()
{
	while (!this->tweenQueue.empty())
	{
		this->tweenQueue.top()->reset();
		this->tweenQueue.pop();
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
		this->tweenQueue.top()->reset();
		this->tweenQueue.pop();
	}
}
