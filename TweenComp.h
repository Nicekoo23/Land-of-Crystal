#pragma once

enum EasingStyle
{
	EASING_LINEAR_IN,
	EASING_LINEAR_OUT,
	EASING_LINEAR_IN_OUT,

	EASING_SINE_IN,
	EASING_SINE_OUT,
	EASING_SINE_IN_OUT,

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

namespace twn
{
	typedef std::vector<float> property_vector;

	struct TransformTwnInf
	{
		sf::Vector2f startPos;
		sf::Vector2f startSize;
		sf::Color startColor;

		sf::Vector2f endPos;
		sf::Vector2f endSize;
		sf::Color endColor;
	};

	class TweenComp
	{
	private:
		class TweenImplementer
		{
		public:
			class SineTween
			{
			public:
				static float easeIn(float t, float b, float c, float d)
				{
					return -c * cos(t / d * (M_PI / 2)) + c + b;
				}
				static float easeOut(float t, float b, float c, float d)
				{
					return c * sin(t / d * (M_PI / 2)) + b;
				}
				static float easeInOut(float t, float b, float c, float d)
				{
					return -c / 2 * (cos(M_PI * t / d) - 1) + b;
				}
			};

			class LinearTween
			{
			public:
				static float easeIn(float t, float b, float c, float d)
				{
					return c * (t / d) + b;
				}
				static float easeOut(float t, float b, float c, float d)
				{
					return c * (t / d) + b;
				}
				static float easeInOut(float t, float b, float c, float d)
				{
					//std::cout << (t / d) << "\n";
					//std::cout << c * (t / d) << "\n";

					return c * (t / d) + b;
				}
			};

			class CubicTween
			{
			public:
				static float easeIn(float t, float b, float c, float d)
				{
					return c * (t /= d) * t * t + b;
				}
				static float easeOut(float t, float b, float c, float d)
				{
					return c * ((t = t / d - 1) * t * t + 1) + b;
				}
				static float easeInOut(float t, float b, float c, float d)
				{
					if ((t /= d / 2) < 1) return c / 2 * t * t * t + b;
					return c / 2 * ((t -= 2) * t * t + 2) + b;
				}
			};
		};

		// unlike the animation component, there is no separate tween class as a way to save tweens, as they have nothing to save
		// I might add a way to eventually save the basic properties to make it easier to reuse them but i'll see

		class TweenExecutor
		{
		public:
			property_vector startValues = { 0,0,0,0 };
			property_vector currentValues = { 0,0,0,0 };
			property_vector targetValues = { 0,0,0,0 };

			uint64_t tween_id;
			uint64_t ownerId;
			uint64_t priority;

			bool done = false;
			bool paused = false;
			bool started = false;

			int repeatTimes = 1;
			int repeated = 0;

			float tweenTime = 0;

			EasingStyle easeStyle;
			PlayType playType;

			ClockComp clockComp{};

			TweenExecutor(
				uint64_t ownerId,
				uint64_t id,
				property_vector start_values, property_vector target_values,
				uint64_t priority,
				EasingStyle easeStyle,
				float duration,
				PlayType playType,
				int repeatTimes = 1
			) : priority(priority)
			{
				startValues = start_values;
				currentValues = start_values;
				targetValues = target_values;

				this->ownerId = ownerId;
				this->tween_id = id;
				this->playType = playType;
				this->easeStyle = easeStyle;
				this->tweenTime = duration;
				this->repeatTimes = repeatTimes;
				this->repeated = false;
				this->done = false;
				this->paused = false;
			};
			~TweenExecutor()
			{
				
			};

			const bool play(const float& dt)
			{
				this->done = false;
				if (started == false)
				{
					// first time playing
					this->started = true;
					clockComp.takeTimeStamp();
				}
				if (this->paused == true) { return this->done; }

				float timePassed = static_cast<float>(clockComp.getElapsedTimeSinceStamp());
				if (this->tweenTime - timePassed > 1.f)
					for (int i = 0; i != this->startValues.size(); ++i)
					{
						this->currentValues.at(i) = TweenImplementer::SineTween::easeInOut(
							timePassed,
							this->startValues.at(i),
							this->targetValues.at(i) - this->startValues.at(i),
							tweenTime
						);
					}
				else
				{
					if (this->playType == LOOP)
					{
						this->repeated += 1;
						if (this->repeatTimes == this->repeated)
						{
							this->finish();
							this->done = true;
						}
						else
							this->reset();
					}
					else if (this->playType == PLAY_ONCE)
					{
						this->finish();
						this->done = true;
					}
				}

				return this->done;
			}

			// puase the tween
			void pause() { paused = true; };
			// resets the tween
			void reset()
			{
				for (int i = 0; i != this->startValues.size(); ++i)
					this->currentValues.at(i) = this->startValues.at(i);
			}
			void finish()
			{
				for (int i = 0; i != this->startValues.size(); ++i)
					this->currentValues.at(i) = this->targetValues.at(i);
			}
		};

		class Compare
		{
		public:
			bool operator() (TweenExecutor& a, TweenExecutor& b) const
			{
				return a.priority < b.priority;
			}
		};

		std::deque<TweenExecutor> tweenQueue;

		bool paused;
	public:
		TweenComp();
		~TweenComp();

		// adds new tween entry to queue and returns its id, this id is important, make sure to save it if needed
		const uint64_t createTween(
			uint64_t ownerId,
			property_vector start_values, property_vector target_values,
			uint64_t priority,
			EasingStyle easeStyle,
			float duration,
			PlayType playType,
			int repeatTimes = 1
		);

		[[nodiscard]] const bool isQueuePlayed() const
		{
			return this->tweenQueue.empty();
		}

		const uint64_t getStoredOwnerId() const
		{
			if (this->tweenQueue.empty() == true)
				return 0;
			return this->tweenQueue.front().ownerId;
		}

		const uint64_t getStoredTweenId() const
		{
			if (this->tweenQueue.empty() == true)
				return 0;
			return this->tweenQueue.front().tween_id;
		}

		const bool isTweenPlayed(const uint64_t tween_id) const
		{
			if (this->tweenQueue.empty())
				return true;
			if (this->tweenQueue.front().tween_id == tween_id && this->tweenQueue.front().done)
				return true;
			return false;
		}

		const bool isPlaying() const
		{
			if (this->tweenQueue.empty())
				return false;
			if (!this->paused && this->tweenQueue.front().started && !this->tweenQueue.front().done)
				return true;

			return false;
		}

		property_vector getCurrentValues() const
		{
			if (this->tweenQueue.empty())
				return {};

			return this->tweenQueue.front().currentValues;
		}

		void playQueue(const float& dt);
		void clearQueue();

		void pause();
		void unpause();

		void skipToEndAndFinish();
	};
};


