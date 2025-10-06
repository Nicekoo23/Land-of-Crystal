#include "stdafx.h"
#include "HitboxComp.h"

HitboxComp::HitboxComp(sf::Sprite& sprite, float offset_x, 
	float offset_y, 
	float width, float height) 
	: sprite(sprite), offsetX(offset_x), offsetY(offset_y) {
	this->hitbox.setPosition(
		{ this->sprite.getPosition().x + offset_x,
		this->sprite.getPosition().y + offset_y }
	);
	this->hitbox.setSize(sf::Vector2f(width, height));
	this->hitbox.setFillColor(sf::Color::Transparent);
	this->hitbox.setOutlineThickness(1.f);
	this->hitbox.setOutlineColor(sf::Color::Green);
}

HitboxComp::HitboxComp(float xpos,
	float ypos,
	float width, float height)
	: sprite(sprite), offsetX(xpos), offsetY(ypos) {
	this->hitbox.setPosition(
		{ xpos,
		ypos }
	);
	this->hitbox.setSize(sf::Vector2f(width, height));
	this->hitbox.setFillColor(sf::Color::Transparent);
	this->hitbox.setOutlineThickness(1.f);
	this->hitbox.setOutlineColor(sf::Color::Green);
}

HitboxComp::~HitboxComp() {

}

bool HitboxComp::checkIntersect(const sf::FloatRect& frect) {
	return this->hitbox.getGlobalBounds().findIntersection(frect).has_value();
}

void HitboxComp::update() {
	this->hitbox.setPosition(
		{ this->sprite.getPosition().x + this->offsetX,
		this->sprite.getPosition().y + this->offsetY }
	);
}

void HitboxComp::update(float xpos, float ypos) {
	this->hitbox.setPosition(
		{ xpos,
		ypos }
	);
}

void HitboxComp::render(sf::RenderTarget& target) {
	target.draw(this->hitbox);
}