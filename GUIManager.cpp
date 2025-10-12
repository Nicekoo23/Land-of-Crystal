#include "stdafx.h"
#include "GUIManager.h"

gui::GuiManager::GuiManager(sf::RenderTarget& target) : renderer(target)
{
	//buttons.reserve(MAX_GUI_OBJECTS_EACH);
	
}

gui::GuiManager::~GuiManager()
{

}

void gui::GuiManager::addFrame(UI_Info info, const float tileWidth, const sf::Texture& frameTileMap, short unsigned id)
{
	sf::Image tempImage = frameTileMap.copyToImage();
	int intTileWidth = static_cast<int>(tileWidth);

#pragma warning( push )
#pragma warning( disable : 4101 )

	this->textures[info.name + "_TOP_LEFT"].loadFromImage(tempImage, false, sf::IntRect({ 0, 0 }, { intTileWidth, intTileWidth }));
	this->textures[info.name + "_TOP"].loadFromImage(tempImage, false, sf::IntRect({ intTileWidth, 0 }, { intTileWidth, intTileWidth }));
	this->textures[info.name + "_TOP_RIGHT"].loadFromImage(tempImage, false, sf::IntRect({ intTileWidth * 2, 0 }, { intTileWidth, intTileWidth }));

	this->textures[info.name + "_CENTER_LEFT"].loadFromImage(tempImage, false, sf::IntRect({ 0, intTileWidth }, { intTileWidth, intTileWidth }));
	this->textures[info.name + "_CENTER"].loadFromImage(tempImage, false, sf::IntRect({ intTileWidth, intTileWidth }, { intTileWidth, intTileWidth }));
	this->textures[info.name + "_CENTER_RIGHT"].loadFromImage(tempImage, false, sf::IntRect({ intTileWidth * 2, intTileWidth }, { intTileWidth, intTileWidth }));

	this->textures[info.name + "_BOTTOM_LEFT"].loadFromImage(tempImage, false, sf::IntRect({ 0, intTileWidth * 2 }, { intTileWidth, intTileWidth }));
	this->textures[info.name + "_BOTTOM"].loadFromImage(tempImage, false, sf::IntRect({ intTileWidth, intTileWidth * 2 }, { intTileWidth, intTileWidth }));
	this->textures[info.name + "_BOTTOM_RIGHT"].loadFromImage(tempImage, false, sf::IntRect({ intTileWidth * 2, intTileWidth * 2 }, { intTileWidth, intTileWidth }));

#pragma warning( pop )

	this->textures[info.name + "_TOP_LEFT"].setRepeated(true);
	this->textures[info.name + "_TOP"].setRepeated(true);
	this->textures[info.name + "_TOP_RIGHT"].setRepeated(true);

	this->textures[info.name + "_CENTER_LEFT"].setRepeated(true);
	this->textures[info.name + "_CENTER"].setRepeated(true);
	this->textures[info.name + "_CENTER_RIGHT"].setRepeated(true);

	this->textures[info.name + "_BOTTOM_LEFT"].setRepeated(true);
	this->textures[info.name + "_BOTTOM"].setRepeated(true);
	this->textures[info.name + "_BOTTOM_RIGHT"].setRepeated(true);


	frames[info.name] = std::make_unique<gui::Frame>(
		gui::Frame(
			info.name,
			info.pos.x,
			info.pos.y,
			info.zindex,
			info.size.x,
			info.size.y,
			tileWidth,
			this->textures[info.name + "_TOP_LEFT"], this->textures[info.name + "_TOP"], this->textures[info.name + "_TOP_RIGHT"],
			this->textures[info.name + "_CENTER_LEFT"], this->textures[info.name + "_CENTER"], this->textures[info.name + "_CENTER_RIGHT"],
			this->textures[info.name + "_BOTTOM_LEFT"], this->textures[info.name + "_BOTTOM"], this->textures[info.name + "_BOTTOM_RIGHT"],
			id
		)
		);

	//sortedElements.insert({ zindex, std::move(frames[name]) });
	//this->ui_modifiers[info.name] = std::bind(&gui::Frame::modifier, uiObjects[info.name], std::placeholders::_1, std::placeholders::_2);
}

void gui::GuiManager::addTextLabel(UI_Info info,
	unsigned charSize, sf::Font& font,
	std::string text)
{

	textLabels[info.name] = std::make_unique<gui::TextLabel>(
		gui::TextLabel(
			info.name,
			info.pos.x,
			info.pos.y,
			info.zindex,
			info.size.x,
			info.size.y,
			charSize, font,
			text
		)
	);

	//sortedElements.insert({ z_index, textLabels[name] });
	//this->ui_modifiers[info.name] = std::bind(&gui::TextLabel::modifier, uiObjects[info.name], std::placeholders::_1, std::placeholders::_2);
}

void gui::GuiManager::addTextButton(UI_Info info,
	sf::Font& font, std::string text, unsigned charSize,
	short unsigned id)
{
	textButtons[info.name] = std::make_unique<gui::TextButton>(
		gui::TextButton(
			info.name,
			info.pos.x,
			info.pos.y,
			info.zindex,
			info.size.x,
			info.size.y,
			font, text, charSize,
			id
		)
	);

	//sortedElements.insert({ z_index, textButtons[name] });
	//this->ui_modifiers[info.name] = std::bind(&gui::TextButton::modifier, uiObjects[info.name], std::placeholders::_1, std::placeholders::_2);
}

void gui::GuiManager::addImageButton(UI_Info info,
	sf::Color idleColor, sf::Color hoverColor, sf::Color activeColor,
	sf::Vector2i textureExtent, sf::Texture& actionAtlas
)
{
	sf::Image tempImage = actionAtlas.copyToImage();

	this->textures[info.name + "_IDLE"].loadFromImage(tempImage, false, sf::IntRect({ 0, 0 }, textureExtent));
	this->textures[info.name + "_HOVER"].loadFromImage(tempImage, false, sf::IntRect({ textureExtent.x, 0 }, textureExtent));
	this->textures[info.name + "_ACTIVE"].loadFromImage(tempImage, false, sf::IntRect({ textureExtent.x * 2, 0 }, textureExtent));

	imageButtons[info.name] = std::make_unique<gui::ImageButton>(
		gui::ImageButton(
			info.name,
			info.pos.x,
			info.pos.y,
			info.zindex,
			info.size.x,
			info.size.y,
			idleColor, hoverColor, activeColor,
			this->textures[info.name + "_IDLE"], this->textures[info.name + "_HOVER"], this->textures[info.name + "_ACTIVE"]
		)
	);

	//sortedElements.insert({ zindex, std::make_shared<gui::ImageButton>(imageButtons[name]) });
	//this->ui_modifiers[info.name] = std::bind(&gui::ImageButton::modifier, uiObjects[info.name], std::placeholders::_1, std::placeholders::_2);
}

void gui::GuiManager::removeFrame(std::string name)
{
	frames.erase(name);
	//uiObjects.erase(name);

	/*auto val = findInSorted(name);
	
	if (val != nullptr)
	{
		std::cout << val.use_count();
		val.reset();
	}*/
}

void gui::GuiManager::update(const sf::Vector2f& mousePos, const float& dt)
{
	/*for (auto itr = uiObjects.begin(); itr != uiObjects.end(); ++itr)
	{
		itr->second->update(mousePos);
	}*/

	for (auto itr = textLabels.begin(); itr != textLabels.end(); ++itr)
	{
		//nothing to update
		itr->second->update(mousePos);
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
	//std::multimap< std::shared_ptr<gui::UIObject>, std::string, Comparator> dst = flip_map(sortedElements);
	for (auto itr = frames.begin(); itr != frames.end(); ++itr)
	{
		//nothing to update
		itr->second->render(this->renderer);
	}

	for (auto itr = textLabels.begin(); itr != textLabels.end(); ++itr)
	{
		//nothing to update
		itr->second->render(this->renderer);
	}

	for (auto itr = buttons.begin(); itr != buttons.end(); ++itr)
	{
		itr->second->render(this->renderer);
	}

	for (auto itr = textButtons.begin(); itr != textButtons.end(); ++itr)
	{
		itr->second->render(this->renderer);
	}

	for (auto itr = imageButtons.begin(); itr != imageButtons.end(); ++itr)
	{
		itr->second->render(this->renderer);
	}

	renderer.render(target);
}
