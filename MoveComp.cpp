#include "stdafx.h"
#include "MoveComp.h"

MoveComp::MoveComp(sf::Sprite& sprite, float maxVel, float accln, float dccln) 
	: sprite(sprite), maxVel(maxVel), accln(accln), deccln(dccln) {
	
}

MoveComp::~MoveComp() {

}

const float& MoveComp::getMaxVelocity() const {
	return this->maxVel;
}

const sf::Vector2f& MoveComp::getVelocity() const {
	return this->vel;
}

const MoveState MoveComp::moving() const
{
	if (this->vel.x == 0.f && this->vel.y == 0.f)
		return IDLE;
	else {
		if (this->vel.x < 0.f && this->vel.y == 0.f)
			return MOVING_LEFT;
		else if (this->vel.x > 0.f && this->vel.y == 0.f)
			return MOVING_RIGHT;
		else if (this->vel.x == 0.f && this->vel.y > 0.f)
			return MOVING_BACK;
		else if (this->vel.x == 0.f && this->vel.y < 0.f)
			return MOVING_FRONT;
		else if (this->vel.x < 0.f && this->vel.y > 0.f)
			return MOVING_BACK_LEFT;
		else if (this->vel.x < 0.f && this->vel.y < 0.f)
			return MOVING_FRONT_LEFT;
		else if (this->vel.x > 0.f && this->vel.y > 0.f)
			return MOVING_BACK_RIGHT;
		else
			return MOVING_FRONT_RIGHT;
	}

	return INVALID_MOVEMENT;
}

void MoveComp::move(const float dir_x, const float dir_y, const float& dt) {
	// acceleration
	this->vel.x += this->accln * dir_x;
	this->vel.y += this->accln * dir_y;
}

void MoveComp::update(const float& dt) {
	// decceleration

	// for x
	if (this->vel.x > 0.f) { // check for right
		//max vel check pos X
		(this->vel.x > this->maxVel) ? this->vel.x = this->maxVel : true;

		//decceleration
		this->vel.x -= deccln;
		(this->vel.x < 0.f) ? this->vel.x = 0 : true;
	}
	else if (this->vel.x < 0.f) {
		// max vel check neg x
		(this->vel.x < -this->maxVel) ? this->vel.x = -this->maxVel : true;

		//decceleration
		this->vel.x += deccln;
		(this->vel.x > 0.f) ? this->vel.x = 0 : true;
	}

	// for y
	if (this->vel.y > 0.f) { // check for right
		// max vel check pos y
		(this->vel.y > this->maxVel) ? this->vel.y = this->maxVel : true;

		// decceleration
		this->vel.y -= deccln;
		(this->vel.y < 0.f) ? this->vel.y = 0 : true;
	}
	else if (this->vel.y < 0.f) {
		// max vel check neg y
		(this->vel.y < -this->maxVel) ? this->vel.y = -this->maxVel : true;

		this->vel.y += deccln;
		(this->vel.y > 0.f) ? this->vel.y = 0 : true;
	}

	//final movement
	this->sprite.move(this->vel * dt);
}
