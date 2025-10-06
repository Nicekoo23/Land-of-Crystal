#pragma once

#include "State.h"
#include "PauseMenu.h"
#include "Gui.h"
#include "TileMap.h"

class State;
class PauseMenu;
class Gui;
class TileMap;

class EditorState : 
	public State {

private:
	sf::Font font;
	//sf::Text cursorText;
	PauseMenu* pmenu;

	gui::GuiManager gui_manager;

	TileMap* tileMap;

	sf::IntRect textureRect;
	sf::RectangleShape selectorRect;

	gui::TextureSelector* texSelector;

	void initVariables();
	void initBackground();
	void initFonts();
	void initKeybinds();
	void initGui();
	void initPauseMenu();
	void initTileMap();

public:
	EditorState(StateData* stateData, sf::Font& font);
	virtual ~EditorState();

	void updateInput(const float& dt);
	void updateEditorInput(const float& dt);
	void updateButtons();
	void updateGui();
	void updatePauseMenuButtons(const float& dt);
	void update(const float& dt);

	void renderButtons(sf::RenderTarget& target);
	void renderGui(sf::RenderTarget& target);
	void render(sf::RenderTarget* target = NULL);
};