#pragma once

#include "MainMenuState.h"

class GameCore {
private:
	GraphicsSettings gfxSettings;
	StateData stateData;
	sf::RenderWindow* window;
	sf::RenderTexture* renderTexture;
	sf::RenderTexture* rendTexGUI;
	sf::View* view;

	std::optional<sf::Event> sfEvent;

	sf::Clock dtClock;
	float dt;

	std::stack<State*> states;
	std::map<std::string, int> supportedKeys;

	float gridSize;
	bool paused;

	void initVariables();
	void initGraphicsSettings();
	void initStateData();
	void initWindow();
	void initKeys();
	void initStates();
public:
	GameCore();
	virtual ~GameCore();

	void endApplication();

	void updateDt();
	void updateSFMLEvents();
	void update();

	void render();

	void run();

};