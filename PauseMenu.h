#pragma once

#include "GUIManager.h"

class PauseMenu {
private:
	sf::Font& font;
	sf::Text menu_text;

	sf::RectangleShape background;

	gui::GuiManager gui_manager;

	bool buttonPressed = false;

public:
	PauseMenu(sf::VideoMode& baseResolution, sf::Font& font, const float& tileWidth, const std::string frameMapName);
	virtual ~PauseMenu();

	//std::map<std::string, gui::Button*>& getButtons();

	const bool isButtonPressed(const std::string name);
	void addButton(const std::string name, float y, const std::string text);
	void update(const sf::Vector2f& mousePos);
	void render(sf::RenderTarget& target);
};

