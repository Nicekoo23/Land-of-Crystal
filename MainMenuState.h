#pragma once

#include "GameState.h"
#include "EditorState.h"
#include "SettingsState.h"
#include "GuiManager.h"
#include "GuiLib.h"

class MainMenuState :
    public State {
private:
	std::map<std::string, sf::Texture> textures;
	sf::RectangleShape background;
	sf::Font font;

	gui::GuiManager guiManager;
	gui2::GuiLib guiLib;

	void initVariables();
	void initBackground();
	void initFonts();
	void initKeybinds();
	void initButtons();
public:
	MainMenuState(StateData* state_data);
	virtual ~MainMenuState();

	void updateInput(const float& dt);
	void updateButtons();
	void update(const float& dt);
	void renderButtons(sf::RenderTarget& target);
	void render(sf::RenderTarget* target);
};

