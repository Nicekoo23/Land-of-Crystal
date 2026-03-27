#include "stdafx.h"
#include "GUIManager.h"

gui::GuiManager::GuiManager() : renderer()
{
	//buttons.reserve(MAX_GUI_OBJECTS_EACH);
	
}

gui::GuiManager::~GuiManager()
{

}

void gui::GuiManager::addFrame(UI_Info info, const float tileWidth, std::string frameMapName, short unsigned id)
{
	//std::cout << info.name << "\n";
	frames.insert({info.name,
		std::make_unique<gui::Frame>(
		gui::Frame(
			info.pos.x,
			info.pos.y,
			info.zindex,
			info.size.x,
			info.size.y,
			tileWidth,
			*ResourceRegistry::getTextureAtlas(frameMapName),
			id
		)
		)
	});

	//sortedElements.insert({ zindex, std::move(frames[name]) });
	//this->ui_modifiers[info.name] = std::bind(&gui::Frame::modifier, uiObjects[info.name], std::placeholders::_1, std::placeholders::_2);
}

void gui::GuiManager::addTextLabel(UI_Info info,
	unsigned charSize, sf::Font& font,
	std::string text)
{

	textLabels.insert({ info.name,
		std::make_unique<gui::TextLabel>(
		gui::TextLabel(
			info.pos.x,
			info.pos.y,
			info.zindex,
			info.size.x,
			info.size.y,
			charSize, font,
			text
		)
		)
	});

	//sortedElements.insert({ z_index, textLabels[name] });
	//this->ui_modifiers[info.name] = std::bind(&gui::TextLabel::modifier, uiObjects[info.name], std::placeholders::_1, std::placeholders::_2);
}

void gui::GuiManager::addTextFrame(UI_Info info, unsigned charSize, sf::Font& font, std::string text, const float tileWidth, const std::string frameMapName)
{
	textFrames.insert({ info.name,
		std::make_unique<gui::TextFrame>(
		gui::TextFrame(
			info.pos.x,
			info.pos.y,
			info.zindex,
			info.size.x,
			info.size.y,
			charSize,
			font,
			text,
			tileWidth,
			*ResourceRegistry::getTextureAtlas(frameMapName)
		)
		)
		});
}

void gui::GuiManager::addTextButton(UI_Info info,
	sf::Font& font, std::string text, unsigned charSize,
	short unsigned id)
{
	textButtons.insert({ info.name, 
		std::make_unique<gui::TextButton>(
		gui::TextButton(
			info.pos.x,
			info.pos.y,
			info.zindex,
			info.size.x,
			info.size.y,
			font, text, charSize,
			id
		)
		)
	});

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

	auto ptr = std::make_shared<gui::ImageButton>(
		gui::ImageButton(
			info.pos.x,
			info.pos.y,
			info.zindex,
			info.size.x,
			info.size.y,
			idleColor, hoverColor, activeColor,
			this->textures[info.name + "_IDLE"], this->textures[info.name + "_HOVER"], this->textures[info.name + "_ACTIVE"]
		)
		);

	imageButtons.insert({ info.name, ptr });

	//sortedElements.insert({ zindex, std::make_shared<gui::ImageButton>(imageButtons[name]) });
	//this->ui_modifiers[info.name] = std::bind(&gui::ImageButton::modifier, uiObjects[info.name], std::placeholders::_1, std::placeholders::_2);
}

void gui::GuiManager::addTextList(UI_Info info, 
	float padding_x, float padding_y,
	float objWidth, float objHeight)
{
	textLists.insert({ info.name,
		std::make_unique<gui::TextList>(
		gui::TextList(
			info.pos.x,
			info.pos.y,
			info.zindex,
			info.size.x,
			info.size.y,
			padding_x, padding_y,
			objWidth, objHeight
		)
		)
		});
}

void gui::GuiManager::addTextFrameToList(std::string name,
	std::string listName, 
	unsigned charSize, sf::Font& font, std::string text, 
	const float tileWidth, const std::string frameMapName)
{
	textLists[listName]->addTextFrame(
		charSize,
		font,
		text,
		tileWidth,
		*ResourceRegistry::getTextureAtlas(frameMapName)
	);

	//std::cout << "Adding" << "\n";
}

void gui::GuiManager::removeFrame(std::string name)
{
	frames.erase(name);
}

void gui::GuiManager::update(const sf::Vector2f& mousePos, const float& dt)
{
	/*for (auto itr = uiObjects.begin(); itr != uiObjects.end(); ++itr)
	{
		itr->second->update(mousePos);
	}*/

	for (auto itr = frames.begin(); itr != frames.end(); ++itr)
	{
		//nothing to update
		itr->second->update(mousePos);
	}

	for (auto itr = textFrames.begin(); itr != textFrames.end(); ++itr)
	{
		//nothing to update
		itr->second->update(mousePos);
	}

	for (auto itr = textLabels.begin(); itr != textLabels.end(); ++itr)
	{
		//nothing to update
		itr->second->update(mousePos);
	}

	for (auto itr = textLists.begin(); itr != textLists.end(); ++itr)
	{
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

	for (auto itr = textFrames.begin(); itr != textFrames.end(); ++itr)
	{
		//nothing to update
		itr->second->render(this->renderer);
	}

	for (auto itr = textLabels.begin(); itr != textLabels.end(); ++itr)
	{
		//nothing to update
		itr->second->render(this->renderer);
	}

	for (auto itr = textLists.begin(); itr != textLists.end(); ++itr)
	{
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
