#pragma once

#include "GUIManager.h"
#include "State.h"
#include "PauseMenu.h"
#include "TileMap.h"
#include "BattleState.h"

#include "Chunker.h"
#include "EntityManager.h"

class GameState : 
	public State
{
private:
	sf::Font font;
	PauseMenu* pmenu;

	//Chunker* chunker;
	//Player* player;

	TileMap* map;

	gui::GuiManager gui_manager;

	int idLocked = INT_MAX;

	void initFonts();
	void initKeybinds();
	void initTextures();
	void initPauseMenu();
	void initButtons();
	void initTileMap();
	void initPlayers();
public:
	GameState(StateData* stateData);
	virtual ~GameState();

	void updateInput(const float& dt);
	void updatePlayerInput(const float& dt);
	void updateButtons();
	void updatePauseMenuButtons(const float& dt);
	void update(const float& dt);

	void renderButtons(sf::RenderTarget& target);
	void render(sf::RenderTarget* target = NULL);
};

