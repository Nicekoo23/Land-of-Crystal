#include "stdafx.h"
#include "Gui.h"


//////////////////////////////////////////////////////////////////////////////////////////////////////////
// FRAME
//////////////////////////////////////////////////////////////////////////////////////////////////////////

gui::Frame::Frame(
	float x, float y, uint64_t z_index,
	float width, float height,
	const float tileWidth,
	tex::TextureAtlas& atlas,
	short unsigned id
) :
	frameBottom(atlas.getSubImage({1,2})), frameBottomLeft(atlas.getSubImage({ 0,2 })), frameBottomRight(atlas.getSubImage({ 2,2 })),
	frameCenter(atlas.getSubImage({ 1,1 })), frameCenterLeft(atlas.getSubImage({ 0,1 })), frameCenterRight(atlas.getSubImage({ 2,1 })),
	frameTop(atlas.getSubImage({ 1,0 })), frameTopLeft(atlas.getSubImage({ 0,0 })), frameTopRight(atlas.getSubImage({ 2,0 }))
{
	//this->local_id = id;
	this->tileWidth = tileWidth;

	this->position = { x, y };
	this->size = { width, height };
	this->z_index = z_index;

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

	this->fabricateId();
	this->mapFunctionToString();

	this->tweenComp = std::shared_ptr<twn::TweenComp>(new twn::TweenComp());

	//this->name = name;
}

gui::Frame::~Frame()
{
	
}

sf::FloatRect gui::Frame::getExtent()
{
	return sf::FloatRect(this->position, this->size);
}

void gui::Frame::reposition(float newX, float newY)
{
	this->position.x = newX;
	this->position.y = newY;

	this->shape.setPosition({ newX, newY });

	frameTopLeft.setPosition({ newX, newY });
	frameTopRight.setPosition({ newX + size.x - tileWidth, newY });
	frameBottomLeft.setPosition({ newX, newY + size.y - tileWidth });
	frameBottomRight.setPosition({ newX + size.x - tileWidth, newY + size.y - tileWidth });
	frameCenter.setPosition({ newX + tileWidth, newY + tileWidth });
	frameTop.setPosition({ newX + tileWidth, newY });
	frameBottom.setPosition({ newX + tileWidth, newY + size.y - tileWidth });
	frameCenterLeft.setPosition({ newX, newY + tileWidth });
	frameCenterRight.setPosition({ newX + size.x - tileWidth, newY + tileWidth });
}

void gui::Frame::resize(float newWidth, float newHeight)
{
	this->size = { newWidth, newHeight };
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

	this->reposition(this->position.x, this->position.y);
}

void gui::Frame::recolor(sf::Color color)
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
	this->updateTween();
}

void gui::Frame::render(gui::GuiRenderer& target)
{
	target.addToRender(this->z_index, &frameTopLeft);
	target.addToRender(this->z_index, &frameTopRight);
	target.addToRender(this->z_index, &frameBottomLeft);
	target.addToRender(this->z_index, &frameBottomRight);
	target.addToRender(this->z_index, &frameCenter);
	target.addToRender(this->z_index, &frameTop);
	target.addToRender(this->z_index, &frameBottom);
	target.addToRender(this->z_index, &frameCenterLeft);
	target.addToRender(this->z_index, &frameCenterRight);

	if (this->eventCallbacks.onRender)
		this->eventCallbacks.onRender();
}





gui::TextButton::TextButton(
	float x, float y, uint64_t z_index, 
	float width, float height,
	sf::Font& font, std::string text, unsigned charSize,
	short unsigned id) : font(font), text(font, text, charSize)
{
	//this->local_id = id;
	this->buttonState = BTN_IDLE;

	this->position = { x, y };
	this->size = { width, height };
	this->z_index = z_index;

	this->setupDefaultColors();

	this->charSize = charSize;

	this->shape.setPosition(sf::Vector2f(x, y));
	this->shape.setSize(sf::Vector2f(width, height));
	this->shape.setFillColor(this->colors["IDLE_COLOR"]);
	this->shape.setOutlineThickness(1.f);
	this->shape.setOutlineColor(this->colors["OUTLINE_IDLE_COLOR"]);

	//this->t1.loadFromFile("Resources/Images/Sprites/play_button_idle.png");
	//this->t2.loadFromFile("Resources/Images/Sprites/play_button_hover.png");

	//this->shape.setTexture(&t1);

	this->font = font;
	this->text.setString(text);
	this->text.setFillColor(this->colors["TEXT_IDLE_COLOR"]);
	this->text.setCharacterSize(this->charSize);
	this->text.setPosition(
		{ this->shape.getPosition().x + (this->shape.getGlobalBounds().size.x / 2.f) - this->text.getGlobalBounds().size.x / 2.f,
		this->shape.getPosition().y + (this->shape.getGlobalBounds().size.y / 2.f) - this->text.getGlobalBounds().size.y / 2.f }
	);

	this->fabricateId();
	this->mapFunctionToString();

	this->tweenComp = std::shared_ptr<twn::TweenComp>(new twn::TweenComp());

	//this->name = name;
}

gui::TextButton::~TextButton()
{
}

const std::string gui::TextButton::getText() const {
	return this->text.getString();
}

void gui::TextButton::setText(const std::string text) {
	this->text.setString(text);
}

void gui::TextButton::reposition(float newX, float newY)
{
	this->shape.setPosition({ newX, newY });
	this->position = { newX,newY };
}

void gui::TextButton::resize(float width, float height)
{
	//this->shape.setScale();

}

void gui::TextButton::recolor(sf::Color color)
{
	this->shape.setFillColor(color);
}

void gui::TextButton::update(const sf::Vector2f& mousePos)
{
	this->buttonState = BTN_IDLE;
	if (this->shape.getGlobalBounds().contains(mousePos) && !disabled) {
		this->buttonState = BTN_HOVER;
		if (this->eventCallbacks.onHover)
			this->eventCallbacks.onHover();

		if (InputManager::returnMouseButtonAction(sf::Mouse::Button::Left) == INPUT_PRESSED) {
			this->buttonState = BTN_ACTIVE;
			if (this->eventCallbacks.onPress)
				this->eventCallbacks.onPress();
		}
	}

	switch (this->buttonState) {
	case BTN_IDLE:
		//this->shape.setTexture(&t1);
		this->text.setFillColor(this->colors["TEXT_IDLE_COLOR"]);
		this->text.setCharacterSize(this->charSize);
		this->text.setPosition(
			{ this->position.x + (this->shape.getGlobalBounds().size.x / 2.f) - this->text.getGlobalBounds().size.x / 2.f,
			this->position.x + (this->shape.getGlobalBounds().size.y / 2.f) - this->text.getGlobalBounds().size.y / 2.f }
		);

		this->shape.setSize(this->size);
		this->shape.setPosition(this->position);
		this->shape.setFillColor(this->colors["IDLE_COLOR"]);
		this->shape.setOutlineColor(this->colors["OUTLINE_IDLE_COLOR"]);

		break;
	case BTN_HOVER:
		//this->shape.setTexture(&t2);
		this->text.setFillColor(this->colors["TEXT_HOVER_COLOR"]);
		//this->text.setCharacterSize(this->btnInfo.charSize + 10);
		//this->text.setPosition(
			//this->xPos - 25.f + (this->shape.getGlobalBounds().width / 2.f) - this->text.getGlobalBounds().width / 2.f,
			//this->yPos - 10.f + (this->shape.getGlobalBounds().height / 2.f) - this->text.getGlobalBounds().height / 2.f
		//);

		//this->shape.setSize(sf::Vector2f(this->width + 50.f, this->height + 20.f));
		//this->shape.setPosition(sf::Vector2f(this->xPos - 25.f, this->yPos - 10.f));
		this->shape.setFillColor(this->colors["HOVER_COLOR"]);
		this->shape.setOutlineColor(this->colors["OUTLINE_HOVER_COLOR"]);

		break;
	case BTN_ACTIVE:
		//this->shape.setTexture(&t1);
		this->text.setFillColor(this->colors["TEXT_ACTIVE_COLOR"]);
		this->text.setCharacterSize(this->charSize);
		this->text.setPosition(
			{ this->position.x + (this->shape.getGlobalBounds().size.x / 2.f) - this->text.getGlobalBounds().size.x / 2.f,
			this->position.x + (this->shape.getGlobalBounds().size.y / 2.f) - this->text.getGlobalBounds().size.y / 2.f }
		);

		this->shape.setSize(this->size);
		this->shape.setPosition(this->position);
		this->shape.setFillColor(this->colors["ACTIVE_COLOR"]);
		this->shape.setOutlineColor(this->colors["OUTLINE_ACTIVE_COLOR"]);

		break;
	default:
		this->shape.setFillColor(sf::Color::Black);
		this->text.setFillColor(sf::Color::Magenta);
		this->shape.setOutlineColor(sf::Color::Magenta);
	}

	this->updateTween();
}

void gui::TextButton::render(gui::GuiRenderer& target)
{
	target.addToRender(this->z_index, &this->shape);
	target.addToRender(this->z_index, &this->text);

	if (this->eventCallbacks.onRender)
		this->eventCallbacks.onRender();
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
gui::ImageButton::ImageButton(
	float x, float y, uint64_t z_index, float width, float height,
	sf::Color idleColor, sf::Color hoverColor, sf::Color activeColor,
	sf::Texture& idleTexture, sf::Texture& hoverTexture, sf::Texture& activeTexture, short unsigned id)
	: textureIdle(idleTexture), textureHover(hoverTexture), textureActive(activeTexture) {
	//this->local_id = id;
	this->buttonState = BTN_IDLE;

	this->position = { x, y };
	this->size = { width, height };
	this->z_index = z_index;

	this->idleColor = idleColor;
	this->hoverColor = hoverColor;
	this->activeColor = activeColor;

	this->shape.setPosition(sf::Vector2f(x, y));
	this->shape.setSize(sf::Vector2f(width, height));

	this->shape.setTexture(&idleTexture);

	this->fabricateId();
	this->mapFunctionToString();

	this->tweenComp = std::shared_ptr<twn::TweenComp>(new twn::TweenComp());

	//this->name = name;
}

gui::ImageButton::~ImageButton() {

}

void gui::ImageButton::reposition(float newX, float newY)
{
	this->shape.setPosition({ newX, newY });
	this->position = { newX,newY };
}

void gui::ImageButton::resize(float width, float height)
{

}

void gui::ImageButton::recolor(sf::Color color)
{
	this->shape.setFillColor(color);
}

void gui::ImageButton::update(const sf::Vector2f& mousePos)
{
	this->buttonState = BTN_IDLE;
	if (this->shape.getGlobalBounds().contains(mousePos) && !disabled) {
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

		if (this->eventCallbacks.onHover != nullptr)
			this->eventCallbacks.onHover();

		break;
	case BTN_ACTIVE:
		this->shape.setTexture(&this->textureActive);
		//this->shape.setSize(sf::Vector2f(this->width, this->height));
		//this->shape.setPosition(sf::Vector2f(this->xPos, this->yPos));
		this->shape.setFillColor(this->activeColor);

		if (this->eventCallbacks.onPress != nullptr)
			this->eventCallbacks.onPress();

		break;
	default:
		this->shape.setFillColor(sf::Color::Red);
	}

	this->updateTween();
}

void gui::ImageButton::render(gui::GuiRenderer& target)
{
	target.addToRender(this->z_index, &this->shape);

	if (this->eventCallbacks.onRender)
		this->eventCallbacks.onRender();
}


//////////////////////////////////////////////////////////////////////////////////////////////////////////
// DROP DOWN LIST
//////////////////////////////////////////////////////////////////////////////////////////////////////////


gui::DropDownList::DropDownList(
	float x, float y, uint64_t z_index, 
	float width, float height, sf::Font& font, 
	std::string list[], unsigned nrOfElements, unsigned default_index)
	: font(font), showList(false), keytimeMax(1.f), keytime(0.f) {
	//unsigned nOfElements = sizeof(list) / sizeof(std::string);
	this->position = { x, y };
	this->size = { width, height };
	this->z_index = z_index;
	this->id = 0;

	this->activeElement = new gui::TextButton(
		x, y, this->z_index,
		width, height,
		this->font, list[default_index],
		12
	);

	/*
	* gui::button_info(12,
			sf::Color(70, 70, 70, 255), sf::Color(150, 150, 150, 255), sf::Color(20, 20, 20, 255),
			sf::Color(100, 100, 100, 200), sf::Color(200, 200, 200, 255), sf::Color(50, 50, 50, 50),
			sf::Color(200, 200, 200, 255), sf::Color(255, 255, 255, 255), sf::Color(150, 150, 150, 250)
		)
	*/

	for (size_t i = 0; i < nrOfElements; i++) {
		this->list.push_back(
			new gui::TextButton(
				x, y + (i + 1) * height, this->z_index,
				width, height,
				this->font, list[i],
				12,
				i
			)
		);
	}

	/*
	gui::button_info(12,
					sf::Color(70, 70, 70, 255), sf::Color(150, 150, 150, 255), sf::Color(20, 20, 20, 255),
					sf::Color(100, 100, 100, 200), sf::Color(200, 200, 200, 255), sf::Color(50, 50, 50, 50),
					sf::Color(100, 100, 100, 0), sf::Color(200, 200, 200, 0), sf::Color(50, 50, 50, 0)
				),
	*/

	this->fabricateId();
	this->mapFunctionToString();

	this->tweenComp = std::shared_ptr<twn::TweenComp>(new twn::TweenComp());

	//this->name = name;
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
	return this->id;
}

void gui::DropDownList::updateKeytime(const float& dt) {
	if (this->keytime < this->keytimeMax)
		this->keytime += 10.f * dt;
}

void gui::DropDownList::reposition(float newX, float newY)
{

}

void gui::DropDownList::resize(float width, float height)
{

}

void gui::DropDownList::recolor(sf::Color color)
{

}

void gui::DropDownList::update(const sf::Vector2f& mousePos) {
	this->activeElement->update(mousePos);

	/*if (this->activeElement->isPressed() && this->getKeytime())
		if (this->showList)
			this->showList = false;
		else
			this->showList = true;

	if (this->showList) {
		int val = 0;
		for (auto& i : this->list) {
			i->update(mousePos);

			if (i->isPressed() && this->getKeytime()) {
				this->showList = false;
				this->activeElement->setText(i->getText());
				this->id = val;
				break;
			}

			val++;
		}
	}*/

	this->updateTween();
}

void gui::DropDownList::render(gui::GuiRenderer& target) {
	this->activeElement->render(target);

	if (this->showList) {
		for (auto& i : this->list) {
			i->render(target);
		}
	}

	if (this->eventCallbacks.onRender)
		this->eventCallbacks.onRender();
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////
// TEXTURE SELECTOR
//////////////////////////////////////////////////////////////////////////////////////////////////////////

gui::TextureSelector::TextureSelector( 
	float x, float y, uint64_t z_index, 
	float width, float height, float gridSize, sf::Texture& buttonText, const sf::Texture& textureSheet) : sheet(textureSheet) {
	this->position = { x, y };
	this->size = { width, height };
	this->z_index = z_index;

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
		20, 20, this->z_index, 64, 64,
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		buttonText, buttonText, buttonText
	);

	auto fn = [&]() {
		if (this->hidden)
			this->hidden = false;
		else
			this->hidden = true;
	};

	this->hide_btn->subscribeToPressEvent(fn);

	this->fabricateId();
	this->mapFunctionToString();

	this->tweenComp = std::shared_ptr<twn::TweenComp>(new twn::TweenComp());

	//this->name = name;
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

void gui::TextureSelector::reposition(float newX, float newY)
{
	this->shape.setPosition({ newX, newY });
	this->sheet.setPosition({ newX, newY });

	this->position = { newX,newY };
}

void gui::TextureSelector::resize(float width, float height)
{

}

void gui::TextureSelector::recolor(sf::Color)
{

}

void gui::TextureSelector::update(const sf::Vector2f& mousePosWindow) {
	this->hide_btn->update(mousePosWindow);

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

			std::cout << "running\n";

			this->selector.setPosition(
				{ this->shape.getPosition().x + this->mousePosGrid.x * gridSize,
				this->shape.getPosition().y + this->mousePosGrid.y * gridSize }
			);

			this->textRect.position.x = static_cast<int>(this->selector.getPosition().x - this->shape.getPosition().x);
			this->textRect.position.y = static_cast<int>(this->selector.getPosition().y - this->shape.getPosition().y);
		}
		else
		{
		}
	}

	this->updateTween();
}

void gui::TextureSelector::render(gui::GuiRenderer& target) {
	this->hide_btn->render(target);

	if (!this->hidden) {
		target.addToRender(this->z_index, &this->shape);
		target.addToRender(this->z_index, &this->sheet);

		if (this->active)
			target.addToRender(this->z_index, &this->selector);
	}

	this->hide_btn->render(target);

	if (this->eventCallbacks.onRender)
		this->eventCallbacks.onRender();
}




gui::TextLabel::TextLabel(
	float x, float y, uint64_t z_index, 
	float width, float height, unsigned charSize, sf::Font& font, std::string text) : font(font), text(font, text, charSize)
{
	this->position = { x,y };
	this->size = { width, height };
	this->z_index = z_index;
	this->charSize = charSize;

	this->text.setPosition(this->position);
	//this->text.set

	this->fabricateId();
	this->mapFunctionToString();

	this->tweenComp = std::shared_ptr<twn::TweenComp>(new twn::TweenComp());

	//this->name = name;
}

gui::TextLabel::~TextLabel()
{
}

void gui::TextLabel::reposition(float newX, float newY)
{
	this->position = { newX, newY };
	this->text.setPosition(this->position);
}

void gui::TextLabel::resize(float newWidth, float newHeight)
{
	text.setScale(
		{}
	);

	this->size = { newWidth, newHeight };
}

void gui::TextLabel::recolor(sf::Color color)
{
	this->text.setFillColor(color);
}

void gui::TextLabel::setTextColor(std::string targetColor, sf::Color color)
{
	this->colors[targetColor] = color;
	this->recolor(color);
}

void gui::TextLabel::update(const sf::Vector2f& mousePos)
{
	this->updateTween();
}

void gui::TextLabel::render(gui::GuiRenderer& target)
{
	target.addToRender(this->z_index, &this->text);

	if (this->eventCallbacks.onRender)
		this->eventCallbacks.onRender();
}




gui::TextFrame::TextFrame(
	float x, float y, uint64_t z_index, 
	float width, float height, 
	unsigned charSize, sf::Font& font, std::string text, 
	const float tileWidth, 
	tex::TextureAtlas& atlas) :
	frame(x, y, z_index, width, height, tileWidth,
		atlas),
	label(x, y, z_index, width, height,
		charSize, font, text),
	tileWidth(tileWidth)
{
	this->position = { x,y };
	this->size = { width, height };
	this->z_index = z_index;

	this->fabricateId();
	this->mapFunctionToString();

	this->tweenComp = std::shared_ptr<twn::TweenComp>(new twn::TweenComp());
}

gui::TextFrame::~TextFrame()
{
}

void gui::TextFrame::reposition(float newX, float newY)
{
	this->position = { newX, newY };

	frame.reposition(newX, newY);
	label.reposition(newX, newY);
}

void gui::TextFrame::resize(float newWidth, float newHeight)
{
	this->size = { newWidth, newHeight };

	frame.resize(newWidth, newHeight);
	label.resize(newWidth, newHeight);
}

void gui::TextFrame::recolor(sf::Color color)
{
	frame.recolor(color);
	label.recolor(color);
}

void gui::TextFrame::update(const sf::Vector2f& mousePos)
{
	frame.update(mousePos);
	label.update(mousePos);

	this->updateTween();
}

void gui::TextFrame::render(gui::GuiRenderer& target)
{
	frame.render(target);
	label.render(target);

	if (this->eventCallbacks.onRender)
		this->eventCallbacks.onRender();
}




gui::GenericUIList::GenericUIList(
	float x, float y, uint64_t z_index, 
	float width, float height, 
	float padding_x, float padding_y,
	float objWidth, float objHeight)
{
	this->position = { x, y };
	this->size = { width, height };
	this->padding = { padding_x, padding_y };
	this->objSize = { objWidth, objHeight };
	this->z_index = z_index;

	rows = static_cast<unsigned>((width - padding_x) / (objWidth + padding_x));
	columns = static_cast<unsigned>((height - padding_y) / (objHeight + padding_y));

	this->shape.setPosition({ x,y });
	this->shape.setSize({ width, height });

	this->fabricateId();
	this->mapFunctionToString();

	this->tweenComp = std::shared_ptr<twn::TweenComp>(new twn::TweenComp());
}

gui::GenericUIList::~GenericUIList()
{
	objects.clear();
}

/*gui::GenericUIList::GenericUIList(
	float x, float y, uint64_t z_index, 
	float width, float height,
	float objWidth, float objHeight)
{
	this->position = { x, y };
	this->size = { width, height };
	this->padding = { padding_x, padding_y };
	this->z_index = z_index;
}*/

void gui::GenericUIList::reposition(float newX, float newY)
{
}

void gui::GenericUIList::resize(float width, float height)
{
}

void gui::GenericUIList::recolor(sf::Color color)
{
}

void gui::GenericUIList::update(const sf::Vector2f& mousePosWindow)
{
}

void gui::GenericUIList::render(gui::GuiRenderer& target)
{
	if (!disabled)
		for (auto& itr : objects)
			itr->render(target);

	if (this->eventCallbacks.onRender)
		this->eventCallbacks.onRender();
}




gui::TextList::TextList(
	float x, float y, uint64_t z_index, 
	float width, float height, 
	float padding_x, float padding_y,
	float objWidth, float objHeight)
{
	this->position = { x, y };
	this->size = { width, height };
	this->padding = { padding_x, padding_y };
	this->objSize = { objWidth, objHeight };
	this->z_index = z_index;
	this->disabled = false;

	rows = static_cast<unsigned>((width - padding_x) / (objWidth + padding_x));
	columns = static_cast<unsigned>((height - padding_y) / (objHeight + padding_y));

	this->shape.setPosition({ x,y });
	this->shape.setSize({ width, height });

	this->fabricateId();
	this->mapFunctionToString();

	this->tweenComp = std::shared_ptr<twn::TweenComp>(new twn::TweenComp());
}

void gui::TextList::addTextFrame(
	unsigned charSize, sf::Font& font, std::string text, 
	const float tileWidth, 
	tex::TextureAtlas& atlas)
{
	int num_elements = texts.size();
	int num_cols = num_elements / rows;
	int num_rows = num_elements - rows * num_cols;

	sf::Vector2f pos = {
		position.x + padding.x + (objSize.x + padding.x) * num_rows,
		position.y + padding.y + (objSize.y + padding.y) * num_cols
	};

	texts.push_back(
		std::make_shared<gui::TextFrame>(
		gui::TextFrame(
		pos.x, pos.y, this->getZindex() + 1,
		objSize.x, objSize.y,
		charSize, font, text,
		tileWidth,
		atlas
	))
	);

	//std::cout << text << "\n";
}

gui::TextList::~TextList()
{
	texts.clear();
}

void gui::TextList::reposition(float newX, float newY)
{

}

void gui::TextList::resize(float width, float height)
{

}

void gui::TextList::recolor(sf::Color color)
{

}

void gui::TextList::update(const sf::Vector2f& mousePosView)
{
	updateTween();

	if (!disabled)
		for (auto&& itr : texts)
			itr->update(mousePosView);
}

void gui::TextList::render(gui::GuiRenderer& target)
{
	if (!disabled)
		for (auto&& itr : texts)
			itr->render(target);

	if (this->eventCallbacks.onRender)
		this->eventCallbacks.onRender();
}









