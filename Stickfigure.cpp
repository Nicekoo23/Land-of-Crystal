#include "stdafx.h"
#include "Stickfigure.h"

xorshiftr128plus_state Stickfigure::seed = { 342342, 92555 };

void Stickfigure::initVariables() {

}

void Stickfigure::initStats() {
	//empty
}

Stickfigure::Stickfigure(const sf::Texture& texture) : Entity(texture) {
	this->initVariables();
	this->initStats();
}

Stickfigure::Stickfigure(const sf::Texture& texture,const float x_pos, const float y_pos) : Stickfigure(texture) {
	this->sprite.setPosition(sf::Vector2f(x_pos, y_pos));

	this->createHitboxComponent(0.f, 0.f, 32.f, 32.f);
	this->createMovementComponent(3000.0f, 40.f, 35.f);

	this->initStats();
}

Stickfigure::~Stickfigure()
{

}

void Stickfigure::setTexture(sf::Texture& texture) {
	this->sprite.setTexture(texture);
}

void Stickfigure::createHitboxComponent(
	const float offset_x, const float offset_y,
	const float width, const float height
) {
	hitboxComp = std::shared_ptr<HitboxComp>(new HitboxComp(
		this->sprite,
		offset_x, offset_y,
		width, height
	));
}

void Stickfigure::createMovementComponent(const float maxVelocity, const float accln, const float deccln) {
	moveComp = std::shared_ptr<MoveComp>(new MoveComp(this->sprite, maxVelocity, accln, deccln));
}

void Stickfigure::createAnimationComponent(sf::Texture& texture_sheet) {
	animComp = std::shared_ptr<AnimComp>(new AnimComp(this->sprite, texture_sheet));
}

void Stickfigure::setPosition(const float x, const float y) {
	this->sprite.setPosition({x, y});
}

void Stickfigure::move(const float dir_x, const float dir_y, const float& dt) {
	if (this->moveComp) {
		//std::cout << "moving" << std::endl;
		this->moveComp->move(dir_x, dir_y, dt); //sets velocity
	}
}

void Stickfigure::update(const float& dt) {
	//empty for now

	//this->hitboxComp->update();
}

void Stickfigure::render(sf::RenderTarget& target) {
	if (this->sprite.getPosition().x <= 2000.f && this->sprite.getPosition().x >= -100.f &&
		this->sprite.getPosition().y <= 1200.f && this->sprite.getPosition().y >= -100.f) {

		target.draw(this->sprite);

		//if (this->hitboxComp)
			//this->hitboxComp->render(target);
	}
}