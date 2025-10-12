#pragma once

#include "State.h"
#include "GUIManager.h"

class SettingsState 
	: public State 
{
private:
	sf::Texture bgTex;
	sf::RectangleShape background;
	sf::Font font;

	gui::GuiManager gui_manager;
	std::map<std::string, gui::DropDownList*> dropDownLists;

	sf::Text optionsText;

	std::vector<sf::VideoMode> modes;

	void initVariables();
	void initBackground();
	void initFonts();
	void initKeybinds();
	void initGui();
	void initText();
public:
	SettingsState(StateData* stateData, sf::Font& font);
	virtual ~SettingsState();

	void updateInput(const float& dt);
	void updateGui(const float& dt);
	void update(const float& dt);
	void renderGui(sf::RenderTarget& target);
	void render(sf::RenderTarget* target);
};