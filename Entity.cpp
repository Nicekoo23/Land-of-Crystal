#include "stdafx.h"
#include "Entity.h"

xorshiftr128plus_state Entity::entityID_seed = { 1243345, 34355344 };

void Entity::initVariables() {
	this->hitboxComp = NULL;
	this->moveComp = NULL;
	this->animComp = NULL;

	//uint64_t t1 = static_cast<uint64_t>(std::time(0));
	//xorshiftr128plus_state seed = {t1, 762253252};

	this->id = xorshiftr::xorshiftr128plus(&entityID_seed);

	this->sprite.setColor(sf::Color(255, 255, 255, 255));
}

Entity::Entity(const sf::Texture& texture) : sprite(texture) {
	this->initVariables();
	
}

Entity::Entity(const sf::Texture& texture, const float x_pos, const float y_pos) : Entity(texture) {
	this->sprite.setPosition(sf::Vector2f(x_pos, y_pos));
	this->createHitboxComponent(0.f, 0.f, 32.f, 32.f);
}

Entity::~Entity()
{
	this->hitboxComp.reset();
	this->moveComp.reset();
	this->animComp.reset();
}

void Entity::setTexture(sf::Texture& texture) {
	this->sprite.setTexture(texture);
}

void Entity::createHitboxComponent(
	const float offset_x, const float offset_y,
	const float width, const float height
) {
	hitboxComp = std::shared_ptr<HitboxComp>(new HitboxComp(
		this->sprite,
		offset_x, offset_y,
		width, height
	));
}

void Entity::createMovementComponent(const float maxVelocity, const float accln, const float deccln) {
	moveComp = std::shared_ptr<MoveComp>(new MoveComp(this->sprite, maxVelocity, accln, deccln));
}

void Entity::createAnimationComponent(sf::Texture& texture_sheet) {
	animComp = std::shared_ptr<AnimComp>(new AnimComp(this->sprite, texture_sheet));
}

void Entity::setPosition(const float x, const float y) {
	this->sprite.setPosition({ x, y });
}

void Entity::move(const float dir_x, const float dir_y, const float& dt) {
	if (this->moveComp) {
		//std::cout << "MOVE" << "\n";
		this->moveComp->move(dir_x, dir_y, dt); //sets velocity
	}
}

void Entity::update(const float& dt) {
	this->hitboxComp->update();
}

void Entity::render(sf::RenderTarget& target) {
	//if (this->chunk == nullptr)
		//return;

	target.draw(this->sprite);

	if (this->hitboxComp)
		this->hitboxComp->render(target);
}
