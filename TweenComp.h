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
	typedef std::function<void(std::string prop, float, float, float, float)> upd_fn;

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
		//std::function<void(T)> callable;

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

		class Tween_Entry_Base
		{
		public:
			std::string propertyName;

			upd_fn callable;

			virtual void play(const float& dt, float timePassed, float tweenTime) = 0;
			//virtual void reset() = 0;

			Tween_Entry_Base(upd_fn fn, std::string propertyName)
			{
				this->callable = fn;
				this->propertyName = propertyName;
			}
			virtual ~Tween_Entry_Base() {};

			virtual void reset() = 0;
			virtual void finish() = 0;

		};

		class Generic_Tween_Entry : public Tween_Entry_Base
		{
		public:
			float startValue;
			float value;
			float targetValue;

			Generic_Tween_Entry(std::string propertyName, upd_fn fn, float value, float targetValue)
				: Tween_Entry_Base(fn, propertyName)
			{
				this->value = value;
				this->startValue = value;
				this->targetValue = targetValue;
			}

			~Generic_Tween_Entry() {}

			void play(const float& dt, float timePassed, float tweenTime)
			{
				this->value = TweenImplementer::SineTween::easeInOut(timePassed, this->startValue, this->targetValue - this->startValue, tweenTime);
				this->callable(this->propertyName, value, 0.f, 0.f, 0.f);
			}

			// resets the tween
			void reset()
			{
				this->value = this->startValue;
				this->callable(this->propertyName, value, 0.f, 0.f, 0.f);
			}
			void finish()
			{
				this->value = this->targetValue;
				this->callable(this->propertyName, value, 0.f, 0.f, 0.f);
			}
		};

		class Vector3f_Tween_Entry : public Tween_Entry_Base
		{
		public:
			sf::Vector3f startValue;
			sf::Vector3f value;
			sf::Vector3f targetValue;

			Vector3f_Tween_Entry(std::string propertyName, upd_fn fn, sf::Vector3f value, sf::Vector3f targetValue)
				: Tween_Entry_Base(fn, propertyName)
			{
				this->value = value;
				this->startValue = value;
				this->targetValue = targetValue;

				//this->clockComp = ClockComp();
			}

			~Vector3f_Tween_Entry() {}

			void play(const float& dt, float timePassed, float tweenTime)
			{
				this->value = {
						TweenImplementer::SineTween::easeInOut(timePassed, this->startValue.x, this->targetValue.x - this->startValue.x, tweenTime),
						TweenImplementer::SineTween::easeInOut(timePassed, this->startValue.y, this->targetValue.y - this->startValue.y, tweenTime),
						TweenImplementer::SineTween::easeInOut(timePassed, this->startValue.z, this->targetValue.z - this->startValue.z, tweenTime)
				};

				this->callable(this->propertyName, value.x, value.y, value.z, 0.f);
			}

			void reset() 
			{ 
				this->value = this->startValue; 
				this->callable(this->propertyName, value.x, value.y, value.z, 0.f); 
			}
			void finish()
			{
				this->value = this->targetValue;
				this->callable(this->propertyName, value.x, value.y, value.z, 0.f);
			}
		};

		class Vector2f_Tween_Entry : public Tween_Entry_Base
		{
		public:
			sf::Vector2f startValue;
			sf::Vector2f value;
			sf::Vector2f targetValue;

			Vector2f_Tween_Entry(std::string propertyName, upd_fn fn, sf::Vector2f value, sf::Vector2f targetValue)
				: Tween_Entry_Base(fn, propertyName)
			{
				this->value = value;
				this->startValue = value;
				this->targetValue = targetValue;
			}

			~Vector2f_Tween_Entry() {}

			void play(const float& dt, float timePassed, float tweenTime)
			{
				this->value = {
						TweenImplementer::SineTween::easeInOut(timePassed, this->startValue.x, this->targetValue.x - this->startValue.x, tweenTime),
						TweenImplementer::SineTween::easeInOut(timePassed, this->startValue.y, this->targetValue.y - this->startValue.y, tweenTime)
				};


				this->callable(this->propertyName, value.x, value.y, 0.f, 0.f);
			}

			void reset()
			{
				this->value = this->startValue;
				this->callable(this->propertyName, value.x, value.y, 0.f, 0.f);
			}
			void finish()
			{
				this->value = this->targetValue;
				this->callable(this->propertyName, value.x, value.y, 0.f, 0.f);
			}
		};

		class Color_Tween_Entry : public Tween_Entry_Base
		{
		public:
			sf::Color startValue;
			sf::Color value;
			sf::Color targetValue;

			Color_Tween_Entry(std::string propertyName, upd_fn fn, sf::Color value, sf::Color targetValue)
				: Tween_Entry_Base(fn, propertyName)
			{
				this->value = value;
				this->startValue = value;
				this->targetValue = targetValue;
			}

			~Color_Tween_Entry() {}

			void play(const float& dt, float timePassed, float tweenTime)
			{
				this->value = {
						static_cast<uint8_t>(TweenImplementer::SineTween::easeInOut(timePassed, this->startValue.r, this->targetValue.r - this->startValue.r, tweenTime)),
						static_cast<uint8_t>(TweenImplementer::SineTween::easeInOut(timePassed, this->startValue.g, this->targetValue.g - this->startValue.g, tweenTime)),
						static_cast<uint8_t>(TweenImplementer::SineTween::easeInOut(timePassed, this->startValue.b, this->targetValue.b - this->startValue.b, tweenTime)),
						static_cast<uint8_t>(TweenImplementer::SineTween::easeInOut(timePassed, this->startValue.a, this->targetValue.a - this->startValue.a, tweenTime))
				};

				this->callable(this->propertyName, value.r, value.g, value.b, value.a);
			}

			void reset()
			{
				this->value = this->startValue;
				this->callable(this->propertyName, value.r, value.g, value.b, value.a);
			}
			void finish()
			{
				this->value = this->targetValue;
				this->callable(this->propertyName, value.r, value.g, value.b, value.a);
			}

		};

		class TweenBatch
		{
		public:
			const uint64_t _tween_id;
			const uint64_t _priority;

			const uint64_t ownerId;

			bool done;
			bool paused;
			bool started = false;

			int repeatTimes;
			int repeated;

			float tweenTime;

			EasingStyle easeStyle;
			PlayType playType;

			ClockComp clockComp;

			std::vector<Tween_Entry_Base*> tweens;

			TweenBatch(uint64_t ownerId, uint64_t id, uint64_t priority, EasingStyle easeStyle, float duration, PlayType playType, int repeatTimes = 1)
				: _tween_id(id), _priority(priority), ownerId(ownerId)
			{
				this->playType = playType;
				this->easeStyle = easeStyle;
				this->tweenTime = duration;
				this->repeatTimes = repeatTimes;
				this->repeated = false;
				this->done = false;
				this->paused = false;

				clockComp = ClockComp();
			};

			~TweenBatch()
			{
				tweens.clear();
			}

			void addTweenEntry(Tween_Entry_Base* entry) { tweens.push_back(entry); }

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
					for (auto twn : tweens)
						twn->play(dt, timePassed, tweenTime);
				else
				{
					if (this->playType == LOOP)
					{
						this->repeated += 1;
						if (this->repeatTimes == this->repeated)
						{
							this->finish();
						}
						else
							this->reset();
					}
					else if (this->playType == PLAY_ONCE)
					{
						this->finish();
					}
				}

				return this->done;
			}
			void pause() { paused = true; }
			void reset()
			{
				this->started = false;
				this->done = false;
				for (auto twn : tweens)
					twn->reset();
			}
			void finish()
			{
				this->done = true;
				for (auto twn : tweens)
					twn->finish();
			}
		};

		class Compare
		{
		public:
			bool operator() (std::shared_ptr<TweenBatch>& a, std::shared_ptr<TweenBatch>& b) const
			{
				return a->_priority < b->_priority;
			}
		};

		std::priority_queue<std::shared_ptr<TweenBatch>, std::vector<std::shared_ptr<TweenBatch>>, Compare> tweenQueue;

		bool paused;

	public:
		TweenComp();
		~TweenComp();

		// adds new tween entry to queue and returns its id, this id is important, make sure to save it if needed
		const uint64_t createTransformBatch(
			std::function<void(std::string, float, float, float, float)> callable,
			uint64_t ownerId,
			uint64_t priority,
			TransformTwnInf info,
			float duration,
			EasingStyle easeStyle,
			PlayType playType,
			int repeatTimes = 1);

		/*
		const uint64_t addGenericTweenToQueue(
			std::string propertyName,
			uint64_t ownerId,
			std::function<void(float, float, float, float)> callable,
			uint64_t priority,
			float valueToTween, float finalValue,
			float duration,
			EasingStyle easeStyle,
			PlayType playType,
			int repeatTimes = 1);

		const uint64_t addVector2fTweenToQueue(
			std::string propertyName,
			uint64_t ownerId,
			std::function<void(float, float, float, float)> callable,
			uint64_t priority,
			sf::Vector2f valueToTween, sf::Vector2f finalValue,
			float duration,
			EasingStyle easeStyle,
			PlayType playType,
			int repeatTimes = 1);

		const uint64_t addVector3fTweenToQueue(
			std::string propertyName,
			uint64_t ownerId,
			std::function<void(float, float, float, float)> callable,
			uint64_t priority,
			sf::Vector3f valueToTween, sf::Vector3f finalValue,
			float duration,
			EasingStyle easeStyle,
			PlayType playType,
			int repeatTimes = 1);

		const uint64_t addColorTweenToQueue(
			std::string propertyName,
			uint64_t ownerId,
			std::function<void(float, float, float, float)> callable,
			uint64_t priority,
			sf::Color valueToTween, sf::Color finalValue,
			float duration,
			EasingStyle easeStyle,
			PlayType playType,
			int repeatTimes = 1);
		*/

		[[nodiscard]] const bool isQueuePlayed() const
		{
			return this->tweenQueue.empty();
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

		[[nodiscard]] const bool isBatchPlayed(const uint64_t ownerId) const
		{
			if (this->isSameId(ownerId) && this->tweenQueue.top()->done)
				return true;
			return false;
		}

		void playQueue(const float& dt);
		void clearQueue();

		void pause();
		void unpause();

		void skipToEndAndFinish();
	};
};


