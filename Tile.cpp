#include "stdafx.h"
#include "Tile.h"

//Tile::Tile() {

//}

Tile::Tile(float x, float y, float gridSizeF, sf::Texture& texture, const sf::IntRect& texture_rect) 
	: text(texture) {
	this->rendText.resize({ (uint32_t)gridSizeF, (uint32_t)gridSizeF });
	this->rendText.clear(sf::Color::Transparent);
	this->shape.setSize(sf::Vector2f(gridSizeF, gridSizeF));
	this->shape.setFillColor(sf::Color::White);
	this->shape.setPosition({x, y});
	//this->shape2.setOutlineThickness(1.f);
	//this->shape2.setOutlineColor(sf::Color::Black);
	//this->shape.setTexture(&texture);
	//this->shape.setTextureRect(texture_rect);
	this->textRects.push_front(texture_rect);

	//this->text = texture;
}

Tile::Tile(float x, float y, float width, float height, sf::Texture& texture, const sf::IntRect& texture_rect)
	: text(texture) {
	this->rendText.resize({ (uint32_t)width, (uint32_t)height });
	this->rendText.clear(sf::Color::Transparent);
	//this->shape.setOrigin(sf::Vector2f(0, height));
	this->shape.setSize(sf::Vector2f(width, height));
	//this->shape.setOrigin(sf::Vector2f(0, 0));
	this->shape.setFillColor(sf::Color::White);
	this->shape.setPosition({ x, y - (height - width) });
	//this->shape2.setOutlineThickness(1.f);
	//this->shape2.setOutlineColor(sf::Color::Black);
	//this->shape.setTexture(&texture);
	//this->shape.setTextureRect(texture_rect);
	this->textRects.push_front(texture_rect);

	//this->text = texture;
}

//Tile::Tile(float x, float y, float gridSizeF, sf::Texture& texture) {
	//this->shape.setScale(sf::Vector2f(2.f, 2.f));
	//this->shape.setColor(sf::Color::Green);
	//this->shape.setPosition(x, y);
	//this->shape.setTexture(texture);
	//this->shape.setOutlineThickness(1.f);
	//this->shape.setOutlineColor(sf::Color::Black);
//}

Tile::~Tile() {
	;
}

const sf::IntRect Tile::getTopIntRect()
{
	return this->textRects.front();
}

void Tile::addTexRect(const sf::IntRect& textRect)
{
	this->textRects.push_front(textRect);
	//this->shape.setTextureRect(this->textRects.front());
}

void Tile::removeTopTexRect()
{
	this->textRects.pop_front();
	//this->shape.setTextureRect(this->textRects.front());
}

bool Tile::isSubLayerEmpty() const
{
	if (this->textRects.empty() || this->textRects.size() == 1)
		return true;
	return false;
}

void Tile::update()
{
	//this->rendText.clear(sf::Color::Transparent);
}

void Tile::render(sf::RenderTarget& target) {
	//this->rendText.clear(sf::Color::Transparent);

	for (auto itr = this->textRects.rbegin(); itr != this->textRects.rend(); ++itr) {
		this->rendText.draw(sf::Sprite(this->text, *itr));
	}

	this->rendText.display();
	this->shape.setTexture(&this->rendText.getTexture());
	//target.draw(this->shape);
	target.draw(this->shape);
}
