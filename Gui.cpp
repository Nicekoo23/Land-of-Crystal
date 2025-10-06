#include "stdafx.h"
#include "Gui.h"


//////////////////////////////////////////////////////////////////////////////////////////////////////////
// FRAME
//////////////////////////////////////////////////////////////////////////////////////////////////////////

gui::Frame::Frame(
	float x, float y,
	float width, float height,
	const float tileWidth,
	sf::Texture& topLeft, sf::Texture& top, sf::Texture& topRight,
	sf::Texture& centerLeft, sf::Texture& center, sf::Texture& centerRight,
	sf::Texture& bottomLeft, sf::Texture& bottom, sf::Texture& bottomRight,
	short unsigned id
) :
	frameBottom(bottom), frameBottomLeft(bottomLeft), frameBottomRight(bottomRight),
	frameCenter(center), frameCenterLeft(centerLeft), frameCenterRight(centerRight),
	frameTop(top), frameTopLeft(topLeft), frameTopRight(topRight)
{
	this->id = id;
	this->tileWidth = tileWidth;

	this->xPos = x;
	this->yPos = y;

	this->width = width;
	this->height = height;

	this->shape.setPosition({ x, y });
	this->shape.setSize({ width, height });

	frameTopLeft.setPosition({ x, y });
	frameTopRight.setPosition({ x + width - tileWidth, y });
	frameBottomLeft.setPosition({ x, y + height - tileWidth });
	frameBottomRight.setPosition({ x + width - tileWidth, y + height - tileWidth });

	frameCenter.setPosition({ x + tileWidth, y + tileWidth });
	frameCenter.setScale(
		{
			(width - (tileWidth * 2)) / tileWidth,
			(height - (tileWidth * 2)) / tileWidth
		}
	);

	frameTop.setPosition({ x + tileWidth, y });
	frameTop.setScale(
		{
			(width - (tileWidth * 2)) / tileWidth,
			1
		}
	);

	frameBottom.setPosition({ x + tileWidth, y + height - tileWidth });
	frameBottom.setScale(
		{
			(width - (tileWidth * 2)) / tileWidth,
			1
		}
	);

	frameCenterLeft.setPosition({ x, y + tileWidth });
	frameCenterLeft.setScale(
		{
			1,
			(height - (tileWidth * 2)) / tileWidth
		}
	);

	frameCenterRight.setPosition({ x + width - tileWidth, y + tileWidth });
	frameCenterRight.setScale(
		{
			1,
			(height - (tileWidth * 2)) / tileWidth
		}
	);
}

gui::Frame::~Frame()
{

}

sf::Vector2f gui::Frame::getPosition()
{
	return sf::Vector2f(this->xPos, this->yPos);
}

sf::Vector2f gui::Frame::getSize()
{
	return sf::Vector2f(this->width, this->height);
}

sf::FloatRect gui::Frame::getExtent()
{
	return sf::FloatRect({ this->xPos, this->yPos }, { this->width, this->height });
}

void gui::Frame::reposition(float newX, float newY)
{
	this->xPos = newX;
	this->yPos = newY;

	this->shape.setPosition({ newX, newY });

	frameTopLeft.setPosition({ newX, newY });
	frameTopRight.setPosition({ newX + width - tileWidth, newY });
	frameBottomLeft.setPosition({ newX, newY + height - tileWidth });
	frameBottomRight.setPosition({ newX + width - tileWidth, newY + height - tileWidth });
	frameCenter.setPosition({ newX + tileWidth, newY + tileWidth });
	frameTop.setPosition({ newX + tileWidth, newY });
	frameBottom.setPosition({ newX + tileWidth, newY + height - tileWidth });
	frameCenterLeft.setPosition({ newX, newY + tileWidth });
	frameCenterRight.setPosition({ newX + width - tileWidth, newY + tileWidth });
}

void gui::Frame::resize(float newWidth, float newHeight)
{
	this->width = newWidth;
	this->height = newHeight;

	this->shape.setSize({ newWidth, newHeight });

	frameCenter.setScale(
		{
			(newWidth - (tileWidth * 2)) / tileWidth,
			(newHeight - (tileWidth * 2)) / tileWidth
		}
	);

	frameTop.setScale(
		{
			(newWidth - (tileWidth * 2)) / tileWidth,
			1
		}
	);

	frameBottom.setScale(
		{
			(newWidth - (tileWidth * 2)) / tileWidth,
			1
		}
	);

	frameCenterLeft.setScale(
		{
			1,
			(newHeight - (tileWidth * 2)) / tileWidth
		}
	);

	frameCenterRight.setScale(
		{
			1,
			(newHeight - (tileWidth * 2)) / tileWidth
		}
	);

	this->reposition(this->xPos, this->yPos);
}

void gui::Frame::setColor(sf::Color color)
{
	frameBottom.setColor(color);
	frameBottomLeft.setColor(color);
	frameBottomRight.setColor(color);
	frameCenter.setColor(color);
	frameCenterLeft.setColor(color);
	frameCenterRight.setColor(color);
	frameTop.setColor(color);
	frameTopLeft.setColor(color);
	frameTopRight.setColor(color);
}

void gui::Frame::update(const sf::Vector2f& mousePos)
{
	//this->reposition(mousePos.x, mousePos.y);
}

void gui::Frame::render(sf::RenderTarget& target)
{
	target.draw(frameTopLeft);
	target.draw(frameTopRight);
	target.draw(frameBottomLeft);
	target.draw(frameBottomRight);
	target.draw(frameCenter);
	target.draw(frameTop);
	target.draw(frameBottom);
	target.draw(frameCenterLeft);
	target.draw(frameCenterRight);
}





gui::TextButton::TextButton(float x, float y, float width, float height,
	sf::Font* font, std::string text,
	button_info info, short unsigned id) : text(*font)
{
	this->id = id;
	this->buttonState = BTN_IDLE;

	this->xPos = x;
	this->yPos = y;
	this->width = width;
	this->height = height;

	this->btnInfo = info;

	this->shape.setPosition(sf::Vector2f(x, y));
	this->shape.setSize(sf::Vector2f(width, height));
	this->shape.setFillColor(this->btnInfo.idleColor);
	this->shape.setOutlineThickness(1.f);
	this->shape.setOutlineColor(this->btnInfo.outlineIdleColor);

	//this->t1.loadFromFile("Resources/Images/Sprites/play_button_idle.png");
	//this->t2.loadFromFile("Resources/Images/Sprites/play_button_hover.png");

	//this->shape.setTexture(&t1);

	this->font = font;
	this->text.setString(text);
	this->text.setFillColor(this->btnInfo.textIdleColor);
	this->text.setCharacterSize(this->btnInfo.charSize);
	this->text.setPosition(
		{ this->shape.getPosition().x + (this->shape.getGlobalBounds().size.x / 2.f) - this->text.getGlobalBounds().size.x / 2.f,
		this->shape.getPosition().y + (this->shape.getGlobalBounds().size.y / 2.f) - this->text.getGlobalBounds().size.y / 2.f }
	);
}

gui::TextButton::~TextButton()
{
}

const bool gui::TextButton::isPressed() const
{
	if (this->buttonState == BTN_ACTIVE)
		return true;
	return false;
}

const std::string gui::TextButton::getText() const {
	return this->text.getString();
}

void gui::TextButton::setText(const std::string text) {
	this->text.setString(text);
}

void gui::TextButton::setID(const short unsigned id) {
	this->id = id;
}

void gui::TextButton::update(const sf::Vector2f& mousePos)
{
	this->buttonState = BTN_IDLE;
	if (this->shape.getGlobalBounds().contains(mousePos)) {
		this->buttonState = BTN_HOVER;

		if (InputManager::returnMouseButtonAction(sf::Mouse::Button::Left) == INPUT_PRESSED) {
			this->buttonState = BTN_ACTIVE;
		}
	}

	switch (this->buttonState) {
	case BTN_IDLE:
		//this->shape.setTexture(&t1);
		this->text.setFillColor(this->btnInfo.textIdleColor);
		this->text.setCharacterSize(this->btnInfo.charSize);
		this->text.setPosition(
			{ this->xPos + (this->shape.getGlobalBounds().size.x / 2.f) - this->text.getGlobalBounds().size.x / 2.f,
			this->yPos + (this->shape.getGlobalBounds().size.y / 2.f) - this->text.getGlobalBounds().size.y / 2.f }
		);

		this->shape.setSize(sf::Vector2f(this->width, this->height));
		this->shape.setPosition(sf::Vector2f(this->xPos, this->yPos));
		this->shape.setFillColor(this->btnInfo.idleColor);
		this->shape.setOutlineColor(this->btnInfo.outlineIdleColor);

		break;
	case BTN_HOVER:
		//this->shape.setTexture(&t2);
		this->text.setFillColor(this->btnInfo.textHoverColor);
		//this->text.setCharacterSize(this->btnInfo.charSize + 10);
		//this->text.setPosition(
			//this->xPos - 25.f + (this->shape.getGlobalBounds().width / 2.f) - this->text.getGlobalBounds().width / 2.f,
			//this->yPos - 10.f + (this->shape.getGlobalBounds().height / 2.f) - this->text.getGlobalBounds().height / 2.f
		//);

		//this->shape.setSize(sf::Vector2f(this->width + 50.f, this->height + 20.f));
		//this->shape.setPosition(sf::Vector2f(this->xPos - 25.f, this->yPos - 10.f));
		this->shape.setFillColor(this->btnInfo.hoverColor);
		this->shape.setOutlineColor(this->btnInfo.outlineHoverColor);

		break;
	case BTN_ACTIVE:
		//this->shape.setTexture(&t1);
		this->text.setFillColor(this->btnInfo.textActiveColor);
		this->text.setCharacterSize(this->btnInfo.charSize);
		this->text.setPosition(
			{ this->xPos + (this->shape.getGlobalBounds().size.x / 2.f) - this->text.getGlobalBounds().size.x / 2.f,
			this->yPos + (this->shape.getGlobalBounds().size.y / 2.f) - this->text.getGlobalBounds().size.y / 2.f }
		);

		this->shape.setSize(sf::Vector2f(this->width, this->height));
		this->shape.setPosition(sf::Vector2f(this->xPos, this->yPos));
		this->shape.setFillColor(this->btnInfo.activeColor);
		this->shape.setOutlineColor(this->btnInfo.outlineActiveColor);

		break;
	default:
		this->shape.setFillColor(sf::Color::Black);
		this->text.setFillColor(sf::Color::Magenta);
		this->shape.setOutlineColor(sf::Color::Magenta);
	}
}

void gui::TextButton::render(sf::RenderTarget& target)
{
	target.draw(this->shape);
	target.draw(this->text);
}



//////////////////////////////////////////////////////////////////////////////////////////////////////////
// IMAGE BUTTON
//////////////////////////////////////////////////////////////////////////////////////////////////////////

/// <summary>
/// Constructer for a textless, texture only button
/// </summary>
/// <param name="x"> - x position of the button</param> 
/// <param name="y"> - y position of the button</param>
/// <param name="width"> - width of the button</param>
/// <param name="height"> - height of the button</param>
/// <param name="idleColor"> - color of button when idle</param>
/// <param name="hoverColor"> - color of button when hovered with mouse</param>
/// <param name="activeColor"> - color of button when activated</param>
/// <param name="idleTexture"> - texture of button when idle</param>
/// <param name="hoverTexture"> - texture of button when hovered with mouse</param>
/// <param name="activeTexture"> - texture of button when activated</param>
/// <param name=""></param>
gui::ImageButton::ImageButton(float x, float y, float width, float height,
	sf::Color idleColor, sf::Color hoverColor, sf::Color activeColor,
	sf::Texture& idleTexture, sf::Texture& hoverTexture, sf::Texture& activeTexture, short unsigned id)
	: textureIdle(idleTexture), textureHover(hoverTexture), textureActive(activeTexture) {
	this->id = id;
	this->buttonState = BTN_IDLE;

	this->xPos = x;
	this->yPos = y;
	this->width = width;
	this->height = height;

	this->idleColor = idleColor;
	this->hoverColor = hoverColor;
	this->activeColor = activeColor;

	this->shape.setPosition(sf::Vector2f(x, y));
	this->shape.setSize(sf::Vector2f(width, height));

	this->shape.setTexture(&idleTexture);
}

gui::ImageButton::~ImageButton() {

}

const bool gui::ImageButton::isPressed() const
{
	if (this->buttonState == BTN_ACTIVE)
		return true;
	return false;
}

void gui::ImageButton::setID(const short unsigned id) {
	this->id = id;
}

void gui::ImageButton::update(const sf::Vector2f& mousePos)
{
	this->buttonState = BTN_IDLE;
	if (this->shape.getGlobalBounds().contains(mousePos)) {
		this->buttonState = BTN_HOVER;

		if (InputManager::returnMouseButtonAction(sf::Mouse::Button::Left) == INPUT_PRESSED) {
			this->buttonState = BTN_ACTIVE;
		}
	}

	switch (this->buttonState) {
	case BTN_IDLE:
		this->shape.setTexture(&this->textureIdle);
		//this->shape.setSize(sf::Vector2f(this->width, this->height));
		//this->shape.setPosition(sf::Vector2f(this->xPos, this->yPos));
		this->shape.setFillColor(this->idleColor);
		break;
	case BTN_HOVER:
		this->shape.setTexture(&this->textureHover);
		//this->shape.setSize(sf::Vector2f(this->width + 50.f, this->height + 20.f));
		//this->shape.setPosition(sf::Vector2f(this->xPos - 25.f, this->yPos - 10.f));
		this->shape.setFillColor(this->hoverColor);
		break;
	case BTN_ACTIVE:
		this->shape.setTexture(&this->textureActive);
		//this->shape.setSize(sf::Vector2f(this->width, this->height));
		//this->shape.setPosition(sf::Vector2f(this->xPos, this->yPos));
		this->shape.setFillColor(this->activeColor);
		break;
	default:
		this->shape.setFillColor(sf::Color::Red);
	}
}

void gui::ImageButton::render(sf::RenderTarget& target)
{
	target.draw(this->shape);
}


//////////////////////////////////////////////////////////////////////////////////////////////////////////
// DROP DOWN LIST
//////////////////////////////////////////////////////////////////////////////////////////////////////////


gui::DropDownList::DropDownList(float x, float y, float width, float height, sf::Font& font, std::string list[], unsigned nrOfElements, unsigned default_index)
	: font(font), showList(false), keytimeMax(1.f), keytime(0.f) {
	//unsigned nOfElements = sizeof(list) / sizeof(std::string);
	this->xPos = x;
	this->yPos = y;
	this->width = width;
	this->height = height;

	this->activeElement = new gui::TextButton(
		x, y, width, height,
		&this->font, list[default_index],
		gui::button_info(12,
			sf::Color(70, 70, 70, 255), sf::Color(150, 150, 150, 255), sf::Color(20, 20, 20, 255),
			sf::Color(100, 100, 100, 200), sf::Color(200, 200, 200, 255), sf::Color(50, 50, 50, 50),
			sf::Color(200, 200, 200, 255), sf::Color(255, 255, 255, 255), sf::Color(150, 150, 150, 250)
		)
	);

	for (size_t i = 0; i < nrOfElements; i++) {
		this->list.push_back(
			new gui::TextButton(
				x, y + (i + 1) * height, width, height,
				&this->font, list[i],
				gui::button_info(12,
					sf::Color(70, 70, 70, 255), sf::Color(150, 150, 150, 255), sf::Color(20, 20, 20, 255),
					sf::Color(100, 100, 100, 200), sf::Color(200, 200, 200, 255), sf::Color(50, 50, 50, 50),
					sf::Color(100, 100, 100, 0), sf::Color(200, 200, 200, 0), sf::Color(50, 50, 50, 0)
				),
				i
			)
		);
	}
}

gui::DropDownList::~DropDownList() {
	delete this->activeElement;

	for (auto*& i : this->list) {
		delete i;
	}
}

const bool gui::DropDownList::getKeytime() {
	if (this->keytime >= this->keytimeMax) {
		this->keytime = 0.f;
		return true;
	}
	return false;
}

const short unsigned& gui::DropDownList::getActiveElementID() const {
	return this->activeElement->getID();
}

void gui::DropDownList::updateKeytime(const float& dt) {
	if (this->keytime < this->keytimeMax)
		this->keytime += 10.f * dt;
}

void gui::DropDownList::update(const sf::Vector2f& mousePos) {
	this->activeElement->update(mousePos);

	if (this->activeElement->isPressed() && this->getKeytime())
		if (this->showList)
			this->showList = false;
		else
			this->showList = true;

	if (this->showList) {
		for (auto& i : this->list) {
			i->update(mousePos);

			if (i->isPressed() && this->getKeytime()) {
				this->showList = false;
				this->activeElement->setText(i->getText());
				this->activeElement->setID(i->getID());
				break;
			}
		}
	}
}

void gui::DropDownList::render(sf::RenderTarget& target) {
	this->activeElement->render(target);

	if (this->showList) {
		for (auto& i : this->list) {
			i->render(target);
		}
	}
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////
// TEXTURE SELECTOR
//////////////////////////////////////////////////////////////////////////////////////////////////////////

gui::TextureSelector::TextureSelector(float x, float y, float width, float height, float gridSize, sf::Texture& buttonText, const sf::Texture& textureSheet) : sheet(textureSheet) {
	this->xPos = x;
	this->yPos = y;
	this->width = width;
	this->height = height;

	this->gridSize = gridSize;
	this->active = false;
	this->hidden = false;

	this->shape.setSize(sf::Vector2f(width, height));
	this->shape.setPosition(sf::Vector2f(x, y));
	this->shape.setFillColor(sf::Color(4, 1, 40, 255));
	this->shape.setOutlineThickness(1.f);
	this->shape.setOutlineColor(sf::Color(250, 250, 250, 255));

	this->sheet.setTexture(textureSheet);
	this->sheet.setPosition({ x, y });

	if (this->sheet.getGlobalBounds().size.x > this->shape.getGlobalBounds().size.x) {
		this->sheet.setTextureRect(sf::IntRect({ 0, 0 }, { (int32_t)this->shape.getGlobalBounds().size.x, (int32_t)this->sheet.getGlobalBounds().size.y }));
	}

	if (this->sheet.getGlobalBounds().size.y > this->shape.getGlobalBounds().size.y) {
		this->sheet.setTextureRect(sf::IntRect({0, 0}, { (int32_t)this->sheet.getGlobalBounds().size.x, (int32_t)this->shape.getGlobalBounds().size.y}));
	}

	this->selector.setPosition({x, y});
	this->selector.setSize(sf::Vector2f(gridSize, gridSize));
	this->selector.setFillColor(sf::Color::Transparent);
	this->selector.setOutlineThickness(1.f);
	this->selector.setOutlineColor(sf::Color::Red);

	this->textRect.size.x = static_cast<int>(gridSize);
	this->textRect.size.y = static_cast<int>(gridSize);

	this->hide_btn = new gui::ImageButton(
		20, 20, 64, 64,
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		buttonText, buttonText, buttonText
	);
}

gui::TextureSelector::~TextureSelector() {
	delete this->hide_btn;
}

const bool& gui::TextureSelector::getActive() const {
	return this->active;
}

const sf::IntRect& gui::TextureSelector::getTextureRect() const {
	return this->textRect;
}

void gui::TextureSelector::update(const sf::Vector2f& mousePosWindow) {
	this->hide_btn->update(mousePosWindow);

	if (this->hide_btn->isPressed()) {
		if (this->hidden)
			this->hidden = false;
		else
			this->hidden = true;
	}

	if (!this->hidden) {
		if (this->shape.getGlobalBounds().contains(mousePosWindow))
			this->active = true;
		else
			this->active = false;

		if (this->active) {
			this->mousePosGrid.x = (mousePosWindow.x -
				static_cast<int>(this->shape.getPosition().x)) /
				static_cast<unsigned>(this->gridSize);

			this->mousePosGrid.y = (mousePosWindow.y -
				static_cast<int>(this->shape.getPosition().y)) /
				static_cast<unsigned>(this->gridSize);

			this->selector.setPosition(
				{ this->shape.getPosition().x + this->mousePosGrid.x * gridSize,
				this->shape.getPosition().y + this->mousePosGrid.y * gridSize }
			);

			this->textRect.position.x = static_cast<int>(this->selector.getPosition().x - this->shape.getPosition().x);
			this->textRect.position.y = static_cast<int>(this->selector.getPosition().y - this->shape.getPosition().y);
		}
	}
}

void gui::TextureSelector::render(sf::RenderTarget& target) {
	this->hide_btn->render(target);

	if (!this->hidden) {
		target.draw(this->shape);
		target.draw(this->sheet);

		if (this->active)
			target.draw(this->selector);
	}

	this->hide_btn->render(target);
}

