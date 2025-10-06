#pragma once

enum PlayType {
	PLAY_ONCE = 0,
	LOOP = 1,
};

struct AnimComp
{
private:
	class Animation {
	public:
		std::string animID;

		sf::Sprite& sprite;
		sf::Texture& textureSheet;

		float fps;
		//float timer;

		ClockComp clockComp;

		bool done;
		int width;
		int height;

		bool paused;

		sf::IntRect startRect;
		sf::IntRect curRect;
		sf::IntRect endRect;

		Animation(sf::Sprite& sprite, sf::Texture& textureSheet, 
			float fps, 
			int start_frames_x, int start_frames_y, int frames_x, int frames_y, int width, int height)
			: sprite(sprite), textureSheet(textureSheet), 
			fps(fps), paused(false), done(false), 
			width(width), height(height) 
		{
			this->startRect = sf::IntRect({ start_frames_x * width, start_frames_y * height }, { width, height });
			this->curRect = this->startRect;
			this->endRect = sf::IntRect({ frames_x * width, frames_y * height }, { width, height });

			this->sprite.setTexture(textureSheet, true);
			this->sprite.setTextureRect(this->startRect);

			clockComp = ClockComp();
		}

		//funcs
		const bool play(const float& increment = 0.f) {
			this->done = false;

			if (this->paused == true) { return this->done; }

			//std::cout << (this->fps + increment) << "\n";
			if (clockComp.getElapsedTimeSinceStamp() >= 1000.f / (this->fps + increment)) {
				//this->timer = 0.f;

				if (this->curRect != this->endRect) {
					this->curRect.position.x += this->width;
				}
				else {
					//std::cout << "Done" << "\n";
					this->done = true;
					this->curRect.position.x = this->startRect.position.x;
				}

				this->sprite.setTextureRect(this->curRect);
				clockComp.takeTimeStamp();
			}

			return this->done;
		}

		const bool play(double mod_fract) {
			if (mod_fract < 0.4f)
				mod_fract = 0.4f;

			return play((float)mod_fract);
		}

		void reset() {
			//this->timer = this->animTimer;
			this->curRect = this->startRect;
			this->done = false;
		}
	};

	struct AnimQueueEntry {
	public:
		uint64_t _anim_id;

		bool isPriority;

		unsigned short playType;
		unsigned short repeatTimes;
		unsigned short repeated;

		std::shared_ptr<Animation> animation;

		/// <summary>
		/// Create a new animation queue entry
		/// <para>
		/// isPriority - if the Animation entry has priority, all entries before it are cleared to play this one
		/// </para>
		/// </summary>
		AnimQueueEntry(uint64_t anim_id, std::shared_ptr<Animation> animation, bool isPriority, unsigned short playType, unsigned short timesToRepeat = 1)
		{
			this->_anim_id = anim_id;

			this->animation = std::shared_ptr<Animation>(animation);
			this->isPriority = isPriority;
			this->playType = playType;
			this->repeatTimes = timesToRepeat;
			this->repeated = 0;
		}

		~AnimQueueEntry()
		{
			this->animation.reset();
		};
	};

	sf::Sprite& sprite;
	sf::Texture& textureSheet;
	std::map<std::string, std::shared_ptr<Animation>> animations;

	std::shared_ptr<Animation> lastAnim;
	//Animation* priorityAnimation;

	std::deque<std::shared_ptr<AnimQueueEntry>> animationQueue;

public:
	AnimComp(sf::Sprite& sprite, sf::Texture& textureSheet);
	virtual ~AnimComp();

	// Accessors
	const bool isDone(const std::string key);

	// the animation linked to the entry is not a duplicate but the original animation, that means that its 'done' member variable updates if other entries are playing this animation as well
	// we need to check if this animation is the current one about to or is being played, then we can guarantee that the 'done' variable has the correct info
	// if it is not the first animation, it has not been played and any info in 'done' is irrelevant and we always return false
	const bool isDone(const uint64_t internal_anim_id);

	// funcs
	void addAnimation(const std::string key,
		float fps,
		int start_frames_x, int start_frames_y, int frames_x, int frames_y, int width, int height
	);

	//returns the internal animation id, useful for searching this animation
	uint64_t addToQueue(const std::string animID, bool isPriority, unsigned short playType, unsigned short repeatTimes = 1);

	bool isQueuePlayed();

	/*const bool& play(
		const std::string key, const float& dt, 
		const bool priority = false
	);
	const bool& play(
		const std::string key, const float& dt, 
		const float& modifier, const float& modifier_max,
		const bool priority = false
	);*/

	void playQueue(const float& dt);
	void clearQueue();

	void pause(const std::string key);
	void unpause(const std::string key);
};


class UIAnimComp {
public:
	//gui::UIObject& object;

};

