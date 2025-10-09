#pragma once


enum EasingStyle
{
	EASING_LINEAR,
	EASING_SINE,
	EASING_CUBIC,
	EASING_QUAD,
	EASING_QUART,
	EASING_QUINT,
	EASING_EXPO,
	EASING_CIRC,
	EASING_BACK,
	EASING_ELASTIC,
	EASING_BOUNCE
};

enum EasingType
{
	EASING_IN,
	EASING_OUT,
	EASING_IN_OUT
};


class TweenComp
{
private:
	// unlike the animation component, there is no separate tween class as way to save tweens, as they have nothing to save
	// I might add a way to eventually save the basic properties to make it easier to reuse them but i'll see
	class TweenQueueEntry
	{
	public:
		const uint64_t _tween_id;
		const uint64_t _priority;

		std::string propertyName;
		const uint64_t ownerId;

		float startValue;
		float value;
		float targetValue;

		//float fps;
		bool done;
		bool paused;

		int repeatTimes;
		int repeated;

		EasingType easeType;
		EasingStyle easeStyle;
		PlayType playType;

		ClockComp clockComp;

		TweenQueueEntry(std::string propertyName, uint64_t ownerId, uint64_t id, uint64_t priority, EasingType easeType, EasingStyle easeStyle, float value, float targetValue, PlayType playType, int repeatTimes = 1) 
			: value(value), _tween_id(id), _priority(priority), ownerId(ownerId)
		{
			this->propertyName = propertyName;
			this->startValue = value;
			this->targetValue = targetValue;
			this->easeType = easeType;
			this->easeStyle = easeStyle;
			this->playType = playType;
			this->repeatTimes = repeatTimes;
			this->repeated = 0;
			this->done = false;
			this->paused = false;

			this->clockComp = ClockComp();
		}

		~TweenQueueEntry() {}

		const bool play(const float& dt)
		{
			this->done = false;
			if (this->paused == true) { return this->done; }
			if (this->targetValue - this->value > 0.1) {
				value += (targetValue - value) * 0.1;
			}
			else 
			{
				if (this->playType == LOOP)
				{
					this->repeated += 1;
					if (this->repeatTimes == this->repeated)
					{
						this->done = true;
						value = targetValue;
					}
					else
					{
						this->reset();
					}
				}
				else if (this->playType == PLAY_ONCE)
				{
					this->done = true;
					value = targetValue;
				}
			}

			clockComp.takeTimeStamp();

			return this->done;
		}

		void pause()
		{
			this->paused = true;
		}

		// resets the tween, note that this resets the reference to the actual value back to its starting value as well
		void reset()
		{
			//this->paused = false;
			this->done = false;
			this->value = this->startValue;
		}
	};

	bool comparePriority(TweenQueueEntry& a, TweenQueueEntry& b)
	{
		return a._priority >= b._priority;
	}

	std::priority_queue<std::shared_ptr<TweenQueueEntry>, std::vector<std::shared_ptr<TweenQueueEntry>>> tweenQueue;

	bool paused;

public:
	TweenComp();
	~TweenComp();

	// adds new tween entry to queue and returns its id, this id is important, make sure to save it if needed
	const uint64_t addToQueue(std::string propertyName, uint64_t ownerId, uint64_t priority, float valueToTween, float finalValue, EasingType easeType, EasingStyle easeStyle);

	[[nodiscard]] const bool isQueuePlayed() const
	{
		return this->tweenQueue.empty();
	}

	[[nodiscard]] const float getValue() const
	{
		if (this->tweenQueue.empty() == true)
			return INT_MAX;

		return this->tweenQueue.top()->value;
	}

	[[nodiscard]] const uint64_t getStoredOwnerId() const
	{
		if (this->tweenQueue.empty() == true)
			return 0;

		return this->tweenQueue.top()->ownerId;
	}

	[[nodiscard]] const bool isSameId(const uint64_t ownerId) const
	{
		if (this->getStoredOwnerId() == 0)
			return false;

		return this->getStoredOwnerId() == ownerId;
	}

	[[nodiscard]] const std::string getTweenedProperty() const
	{
		if (this->tweenQueue.empty() == true)
			return "";

		return this->tweenQueue.top()->propertyName;
	}

	void playQueue(const float& dt);
	void clearQueue();

	void pause();
	void unpause();
};

