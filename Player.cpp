#include "stdafx.h"
#include "Player.h"

void Player::initVariables() {
	this->attacking = false;
}

void Player::initComponents() {
	
}

Player::Player(float x, float y, sf::Texture& texture_sheet) : Entity(texture_sheet) {
	this->initVariables();
	this->initComponents();

	this->setTexture(texture_sheet);
	this->setPosition(x, y);

	this->createHitboxComponent(0.f, 0.f, 96.f, 160.f);
	this->createMovementComponent(3000.0f, 40.f, 35.f);
	this->createAnimationComponent(texture_sheet);

	this->animComp->addAnimation("IDLE_SPIN", 12.f, 0, 0, 9, 0, 160, 160);
	this->animComp->addAnimation("WALK_RIGHT_S", 12.f, 0, 1, 4, 1, 160, 160);
	//this->animComp->addAnimation("WALK_LEFT_S", 6.f, 3, 1, 5, 1, 96, 160);
	//this->animComp->addAnimation("ATTACK", 12.f, 3, 1, 5, 1, 96, 160);
	this->animComp->addAnimation("WALK_RIGHT", 3.0f, 4, 1, 5, 1, 160, 160);
	//this->animComp->addAnimation("WALK_LEFT", 12.0f, 6, 1, 7, 1, 96, 160);

	//this->animComp->addToQueue("IDLE_SPIN", LOOP, 5);
	//this->animComp->addToQueue("WALK_RIGHT", PLAY_ONCE);
	//this->animComp->addToQueue("ATTACK", LOOP, 5);
	//this->animComp->addToQueue("WALK_LEFT", PLAY_ONCE);
	//this->animComp->addToQueue("WALK_RIGHT", PLAY_ONCE);
	//this->animComp->addToQueue("ATTACK", LOOP, 5);
}

Player::~Player() {

}

void Player::setupMovement(MoveState movement) {
	this->animComp->clearQueue();

	//reset the scaling
	if (this->sprite.getScale().x < 0.f) {
		this->sprite.setOrigin({ 0.f, 0.f });
		this->sprite.setScale({ 1.f, 1.f });
	}

	if (movement == MOVING_LEFT)
	{

		if (this->sprite.getScale().x < 0.f) {
			this->sprite.setOrigin({ 0.f, 0.f });
			this->sprite.setScale({ 1.f, 1.f });
		}

		this->animComp->addToQueue("WALK_RIGHT_S", false, PLAY_ONCE);
		this->animComp->addToQueue("WALK_RIGHT", false, LOOP, -1);

		//this->currentPlayer->move(-1.0f, 0.0f, dt);
	}
	else if (movement == MOVING_RIGHT)
	{

		if (this->sprite.getScale().x > 0.f) {
			this->sprite.setOrigin({ 160.f, 0.f });
			this->sprite.setScale({ -1.f, 1.f });
		}

		this->animComp->addToQueue("WALK_RIGHT_S", false, PLAY_ONCE);
		this->animComp->addToQueue("WALK_RIGHT", false, LOOP, -1);
	}
	else if (movement == IDLE)
	{
		this->animComp->addToQueue("IDLE_SPIN", false, LOOP, -1);
	}
}

void Player::updateAttack()
{
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
		this->attacking = true;
}

void Player::updateAnimation(const float& dt)
{
	MoveState plr_move = this->moveComp->moving();
	//std::cout << plr_move << "\n";

	/*if (this->attacking) {
		if (this->sprite.getScale().x > 0.f) // Facing Right
		{
			//this->sprite.setOrigin(0.f, 0.f);
		}
		else // Facing Left
		{
			//this->sprite.setOrigin(0.f, 0.f);
		}

		if (this->animComp->play("ATTACK", dt, true)) {
			this->attacking = false;

			if (this->sprite.getScale().x > 0.f) // Facing Right
			{
				//this->sprite.setOrigin(0.f, 0.f);
			}
			else // Facing Left
			{
				//this->sprite.setOrigin(0.f, 0.f);
			}
		}
	}*/

	//std::cout << plr_move << "\n";

	if (plr_move == IDLE && previousState != IDLE) {}
		//this->animComp->addToQueue("IDLE_SPIN", false, LOOP, -1);
	else if (plr_move == MOVING_RIGHT && previousState != MOVING_RIGHT)
	{
		if (this->sprite.getScale().x < 0.f) {
			this->sprite.setOrigin({ 0.f, 0.f });
			this->sprite.setScale({ 1.f, 1.f });
		}

		//this->animComp->addToQueue("WALK_RIGHT_S", true, PLAY_ONCE);
		//this->animComp->addToQueue("WALK_RIGHT", false, LOOP, -1);
		/*this->animComp->play(
			"WALK_RIGHT", dt,
			this->moveComp->getVelocity().x, this->moveComp->getMaxVelocity()
		);*/
	}
	else if (plr_move == MOVING_LEFT && previousState != MOVING_LEFT)
	{
		if (this->sprite.getScale().x > 0.f) {
			this->sprite.setOrigin({ 160.f, 0.f });
			this->sprite.setScale({ -1.f, 1.f });
		}

		//this->animComp->addToQueue("WALK_RIGHT_S", true, PLAY_ONCE);
		//this->animComp->addToQueue("WALK_RIGHT", false, LOOP, -1);
		/*this->animComp->play(
			"WALK_RIGHT", dt,
			-this->moveComp->getVelocity().x, this->moveComp->getMaxVelocity()
		);*/
	}
	else if (plr_move == MOVING_FRONT) {
		/*this->animComp->play(
			"WALK_RIGHT", dt,
			-this->moveComp->getVelocity().y, this->moveComp->getMaxVelocity()
		);*/
	}
	else if (plr_move == MOVING_BACK) {
		/*this->animComp->play(
			"WALK_RIGHT", dt,
			this->moveComp->getVelocity().y, this->moveComp->getMaxVelocity()
		);*/
	}
	else {}
		//this->animComp->addToQueue("IDLE_SPIN", false, PLAY_ONCE);

	// play the animation queue if it hasn't been played or isn't empty
	if (!this->animComp->isQueuePlayed()) {
		this->animComp->playQueue(dt);
	}
}

void Player::update(const float& dt) {
	//std::cout << dt << "\n";

	this->previousState = this->moveComp->moving();

	this->moveComp->update(dt);

	this->updateAttack();

	this->updateAnimation(dt);

	this->hitboxComp->update();
}
