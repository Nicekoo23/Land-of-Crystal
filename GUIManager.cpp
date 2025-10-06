#include "stdafx.h"
#include "GUIManager.h"

gui::GuiManager::GuiManager()
{
	//buttons.reserve(MAX_GUI_OBJECTS_EACH);
}

gui::GuiManager::~GuiManager()
{

}

void gui::GuiManager::addFrame(std::string name, float x, float y, float width, float height, const float tileWidth, const sf::Texture& frameTileMap, short unsigned id)
{
	sf::Image tempImage = frameTileMap.copyToImage();
	int intTileWidth = static_cast<int>(tileWidth);

#pragma warning( push )
#pragma warning( disable : 4101 )

	this->textures[name + "_TOP_LEFT"].loadFromImage(tempImage, false, sf::IntRect({ 0, 0 }, { intTileWidth, intTileWidth }));
	this->textures[name + "_TOP"].loadFromImage(tempImage, false, sf::IntRect({ intTileWidth, 0 }, { intTileWidth, intTileWidth }));
	this->textures[name + "_TOP_RIGHT"].loadFromImage(tempImage, false, sf::IntRect({ intTileWidth * 2, 0 }, { intTileWidth, intTileWidth }));

	this->textures[name + "_CENTER_LEFT"].loadFromImage(tempImage, false, sf::IntRect({ 0, intTileWidth }, { intTileWidth, intTileWidth }));
	this->textures[name + "_CENTER"].loadFromImage(tempImage, false, sf::IntRect({ intTileWidth, intTileWidth }, { intTileWidth, intTileWidth }));
	this->textures[name + "_CENTER_RIGHT"].loadFromImage(tempImage, false, sf::IntRect({ intTileWidth * 2, intTileWidth }, { intTileWidth, intTileWidth }));

	this->textures[name + "_BOTTOM_LEFT"].loadFromImage(tempImage, false, sf::IntRect({ 0, intTileWidth * 2 }, { intTileWidth, intTileWidth }));
	this->textures[name + "_BOTTOM"].loadFromImage(tempImage, false, sf::IntRect({ intTileWidth, intTileWidth * 2 }, { intTileWidth, intTileWidth }));
	this->textures[name + "_BOTTOM_RIGHT"].loadFromImage(tempImage, false, sf::IntRect({ intTileWidth * 2, intTileWidth * 2 }, { intTileWidth, intTileWidth }));

#pragma warning( pop )

	this->textures[name + "_TOP_LEFT"].setRepeated(true);
	this->textures[name + "_TOP"].setRepeated(true);
	this->textures[name + "_TOP_RIGHT"].setRepeated(true);

	this->textures[name + "_CENTER_LEFT"].setRepeated(true);
	this->textures[name + "_CENTER"].setRepeated(true);
	this->textures[name + "_CENTER_RIGHT"].setRepeated(true);

	this->textures[name + "_BOTTOM_LEFT"].setRepeated(true);
	this->textures[name + "_BOTTOM"].setRepeated(true);
	this->textures[name + "_BOTTOM_RIGHT"].setRepeated(true);


	frames[name] = std::make_shared<gui::Frame>(
		gui::Frame(
			x, y,
			width, height,
			tileWidth,
			this->textures[name + "_TOP_LEFT"], this->textures[name + "_TOP"], this->textures[name + "_TOP_RIGHT"],
			this->textures[name + "_CENTER_LEFT"], this->textures[name + "_CENTER"], this->textures[name + "_CENTER_RIGHT"],
			this->textures[name + "_BOTTOM_LEFT"], this->textures[name + "_BOTTOM"], this->textures[name + "_BOTTOM_RIGHT"],
			id
		)
	);

}

void gui::GuiManager::addTextObject(std::string name, std::string text, sf::Font& font, unsigned int charSize, sf::Vector2f pos, sf::Vector2f scale, sf::Color textColor)
{
	textObjects[name] = std::make_shared<sf::Text>(
		sf::Text(font, text, charSize)
	);

	textObjects[name]->setFillColor(textColor);
	textObjects[name]->setPosition(pos);
	textObjects[name]->setScale(scale);
}

void gui::GuiManager::addButton(std::string name, std::shared_ptr<gui::Button> button)
{
	buttons[name] = button;
}

void gui::GuiManager::addTextButton(std::string name, std::shared_ptr<gui::TextButton> textbutton)
{
	textButtons[name] = textbutton;
}

void gui::GuiManager::addImageButton(
	std::string name,
	sf::Vector2f pos, sf::Vector2f size,
	sf::Color idleColor, sf::Color hoverColor, sf::Color activeColor,
	sf::Vector2i textureExtent, sf::Texture& actionAtlas
)
{
	sf::Image tempImage = actionAtlas.copyToImage();

	this->textures[name + "_IDLE"].loadFromImage(tempImage, false, sf::IntRect({ 0, 0 }, textureExtent));
	this->textures[name + "_HOVER"].loadFromImage(tempImage, false, sf::IntRect({ textureExtent.x, 0 }, textureExtent));
	this->textures[name + "_ACTIVE"].loadFromImage(tempImage, false, sf::IntRect({ textureExtent.x * 2, 0 }, textureExtent));

	imageButtons[name] = std::make_shared<gui::ImageButton>(
		gui::ImageButton(
			pos.x, pos.y,
			size.x, size.y,
			idleColor, hoverColor, activeColor,
			this->textures[name + "_IDLE"], this->textures[name + "_HOVER"], this->textures[name + "_ACTIVE"]
		)
	);
}

void gui::GuiManager::update(const sf::Vector2f& mousePos, const float& dt)
{
	for (auto itr = frames.begin(); itr != frames.end(); ++itr)
	{
		itr->second->update(mousePos);
	}

	for (auto itr = textObjects.begin(); itr != textObjects.end(); ++itr)
	{
		//nothing to update
	}

	for (auto itr = buttons.begin(); itr != buttons.end(); ++itr)
	{
		itr->second->update(mousePos);
	}

	for (auto itr = textButtons.begin(); itr != textButtons.end(); ++itr)
	{
		itr->second->update(mousePos);
	}

	for (auto itr = imageButtons.begin(); itr != imageButtons.end(); ++itr)
	{
		itr->second->update(mousePos);
	}
}

void gui::GuiManager::render(sf::RenderTarget& target)
{
	for (auto itr = frames.begin(); itr != frames.end(); ++itr) {
		itr->second->render(target);
	}

	for (auto itr = textObjects.begin(); itr != textObjects.end(); ++itr)
	{
		target.draw(*itr->second);
	}

	for (auto itr = buttons.begin(); itr != buttons.end(); ++itr) {
		itr->second->render(target);
	}

	for (auto itr = textButtons.begin(); itr != textButtons.end(); ++itr) {
		itr->second->render(target);
	}

	for (auto itr = imageButtons.begin(); itr != imageButtons.end(); ++itr) {
		itr->second->render(target);
	}
}
