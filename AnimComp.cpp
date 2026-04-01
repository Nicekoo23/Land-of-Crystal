#include "stdafx.h"
#include "AnimComp.h"

AnimComp::AnimComp(sf::Sprite& sprite, sf::Texture& textureSheet)
	: sprite(sprite), textureSheet(textureSheet), lastAnim(NULL) {

}

AnimComp::~AnimComp()
{
	this->clearQueue();

	this->lastAnim.reset();

	for (auto& i : this->animations) {
		i.second.reset();
	}
}

const bool AnimComp::isDone(const std::string key)
{
	return this->animations[key]->done;
}

const bool AnimComp::isDone(const uint64_t internal_anim_id)
{
	for (auto animEntry : this->animationQueue)
	{
		if (animEntry->_anim_id == internal_anim_id)
		{
			//std::cout << animEntry->_anim_id << "\n";
			if (animEntry->_anim_id == this->animationQueue.front()->_anim_id)
			{
				//std::cout << "MATCHED" << "\n";
				//std::cout << animEntry->animation->done << "\n";
				return animEntry->animation->done;
			}
			else
			{
				return false;
			}
		}
	}

	std::cout << "The literal animation vanished" << "\n";
	// the animation we're searching for doesn't exist, automatically return true
	return true;
}

void AnimComp::addAnimation(
	const std::string key, 
	float fps,
	int start_frames_x, int start_frames_y, int frames_x, int frames_y, int width, int height
)
{
	this->animations[key] = std::shared_ptr<Animation>(
		new Animation(
			this->sprite, this->textureSheet, 
			fps, 
			start_frames_x, start_frames_y, frames_x, frames_y, width, height
		)
	);

	this->animations[key]->animID = key;
}

// Adds an animation ID to the queue, remember to add animation to component first
const uint64_t AnimComp::addToQueue(const std::string animID, bool isPriority, unsigned short playType, unsigned short repeatTimes) {
	if (isPriority == true) 
	{
		//Priority animation, clear the entire queue
		this->clearQueue();

		this->lastAnim.reset();
	}

	uint64_t id = Randomizer::getRandomNumber();

	//std::cout << "ID : " << id << "\n";

	animationQueue.push_back(
		std::make_shared<AnimQueueEntry>(
			AnimQueueEntry(
				id,
				this->animations[animID],
				isPriority,
				playType, repeatTimes
			)
		)
	);

	if (!this->animationQueue.empty()) {
		this->curRect = this->animationQueue.front()->animation->curRect;
	}

	return id;
}

bool AnimComp::isQueuePlayed() {
	return this->animationQueue.empty();
}

/*const bool& AnimComp::play(const std::string key, const float& dt, const bool priority)
{
	if (!this->isQueuePlayed())
		return false;

	if (this->priorityAnimation) {
		if (this->priorityAnimation == this->animations[key]) {
			if (this->lastAnim != this->animations[key]) {
				if (this->lastAnim != NULL) {
					this->lastAnim->reset();
					this->lastAnim = this->animations[key];
				}
				else
					this->lastAnim = this->animations[key];
			}

			if (this->animations[key]->play(100.0f * dt)) {
				this->priorityAnimation = NULL;
			}
		}
	}
	else {
		if (priority == true)
			this->priorityAnimation = this->animations[key];

		if (this->lastAnim != this->animations[key]) {
			if (this->lastAnim != NULL) {
				this->lastAnim->reset();
				this->lastAnim = this->animations[key];
			}
			else
				this->lastAnim = this->animations[key];
		}

		this->animations[key]->play(100.f * dt);
	}

	return this->animations[key]->done;
}

const bool& AnimComp::play(const std::string key, const float& dt, const float& modifier, const float& modifier_max, const bool priority)
{
	if (!this->isQueuePlayed())
		return false;

	if (this->priorityAnimation) {
		if (this->priorityAnimation == this->animations[key]) {
			if (this->lastAnim != this->animations[key]) {
				if (this->lastAnim != NULL) {
					this->lastAnim->reset();
					this->lastAnim = this->animations[key];
				}
				else
					this->lastAnim = this->animations[key];
			}

			if (this->animations[key]->play((double)(modifier / modifier_max))) {
				this->priorityAnimation = NULL;
			}
		}
	}
	else {
		if (priority == true)
			this->priorityAnimation = this->animations[key];

		if (this->lastAnim != this->animations[key]) {
			if (this->lastAnim != NULL) {
				this->lastAnim->reset();
				this->lastAnim = this->animations[key];
			}
			else
				this->lastAnim = this->animations[key];
		}

		this->animations[key]->play((double)(modifier / modifier_max));
	}

	return this->animations[key]->done;
}*/

void AnimComp::playQueue(const float& dt) {
	// if queue is empty then don't play anything
	if (this->animationQueue.empty()) {
		return;
	}

	//std::cout << animationQueue.front()->animation->animID << "\n";
	
	// is animation a LOOP
	if (this->animationQueue.front()->playType == LOOP)
	{
		// animation is a LOOP
		
		// is animation done
		if (this->animationQueue.front()->animation->done) {
			// animation is a LOOP and its done
			this->animationQueue.front()->animation->reset();

			this->animationQueue.front()->repeated += 1;

			// check how many times animation repeated
			if (this->animationQueue.front()->repeated >= this->animationQueue.front()->repeatTimes) {
				// remove as its repeat time is complete
				this->animationQueue.pop_front();
			}
		}
		else
		{
			// play animation
			// set the last animation to the current one under conditions
			if (this->lastAnim != this->animationQueue.front()->animation) {
				if (this->lastAnim != NULL) {
					this->lastAnim->reset();
					this->lastAnim = this->animationQueue.front()->animation;
				}
				else
					this->lastAnim = this->animationQueue.front()->animation;
			}

			this->animationQueue.front()->animation->play(100.f * dt);
			this->curRect = this->animationQueue.front()->animation->curRect;
		}
	}
	// animation is PLAY ONCE
	else 
	{
		// is animation done
		if (this->animationQueue.front()->animation->done) {
			// animation is PLAY ONCE and its done
			this->animationQueue.front()->animation->reset();
			this->animationQueue.pop_front();
		}
		else
		{
			// play animation
			if (this->lastAnim != this->animationQueue.front()->animation) {
				if (this->lastAnim != NULL) {
					this->lastAnim->reset();
					this->lastAnim = this->animationQueue.front()->animation;
				}
				else
					this->lastAnim = this->animationQueue.front()->animation;
			}

			this->animationQueue.front()->animation->play(100.f * dt);
			this->curRect = this->animationQueue.front()->animation->curRect;
			//std::cout << "DONE : " << this->animationQueue.front()->animation->done << "\n";
		}
	}
}

void AnimComp::clearQueue() {
	for (auto entry : this->animationQueue) {
		entry->animation->reset();
		entry.reset();
	}

	this->animationQueue.clear();
}

void AnimComp::pause(const std::string key) {
	this->animations[key]->paused = true;
}

void AnimComp::unpause(const std::string key) {
	this->animations[key]->paused = false;
}
