#include "stdafx.h"
#include "MainMenuState.h"

void MainMenuState::initVariables() {

}

void MainMenuState::initBackground()
{
	this->background.setSize(
		sf::Vector2f(
			static_cast<float>(this->stateData->window->getSize().x), 
			static_cast<float>(this->stateData->window->getSize().y)
		)
	);

	if (!this->textures["BG"].loadFromFile("Resources/Images/Backgrounds/background.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD BACKGROUND TEXTURE";

	if (!this->textures["PLAY_BUTTON_IDLE"].loadFromFile("Resources/Images/Icons/play_button_idle.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD PLAY_BUTTON_IDLE TEXTURE";

	if (!this->textures["PLAY_BUTTON_ATLAS"].loadFromFile("Resources/Images/Icons/play_button_atlas.png"))
		std::cout << "ERROR::MAIN_MENU_STATE::FAILED TO LOAD PLAY_BUTTON_ATLAS TEXTURE";

	this->background.setTexture(&this->textures["BG"]);
}

void MainMenuState::initFonts() {
	if (!this->font.openFromFile("Fonts/VERDANA.ttf")) {
		throw("ERROR : MAINMENUSTATE : COULD NOT LOAD FONT");
	}
}

void MainMenuState::initKeybinds() {
	std::ifstream ifs("Config/mainmenustate_keybinds.ini");

	if (ifs.is_open()) {
		std::string keybind = "";
		std::string key = "";
		while (ifs >> keybind >> key)
			this->keybinds[keybind] = this->stateData->supportedKeys->at(key);
	}

	ifs.close();
}

void MainMenuState::initButtons() {
	// initialize game state button
	guiManager.addImageButton(
		"GAME_STATE",
		{ 100, 480 }, { 512, 108 },
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		{ 128, 32 },
		this->textures["PLAY_BUTTON_ATLAS"]
	);

	// initialize setting state button
	guiManager.addTextButton(
		"SETTINGS_STATE",
		std::make_shared<gui::TextButton>(
			gui::TextButton(
			100, 580, 250, 50,
			&this->font, "Settings",
			gui::button_info(30,
				sf::Color(70, 70, 70, 0), sf::Color(150, 150, 150, 0), sf::Color(20, 20, 20, 0),
				sf::Color(70, 70, 70, 200), sf::Color(200, 200, 200, 255), sf::Color(20, 20, 20, 50)
			)
		))
	);

	// initialize exit state button
	guiManager.addTextButton(
		"EXIT_STATE",
		std::make_shared<gui::TextButton>(
			gui::TextButton(
			90, 880, 250, 50,
			&this->font, "Exit",
			gui::button_info(30,
				sf::Color(100, 100, 100, 0), sf::Color(150, 150, 150, 0), sf::Color(20, 20, 20, 0),
				sf::Color(100, 100, 100, 200), sf::Color(200, 200, 200, 255), sf::Color(20, 20, 20, 200)
			)
		))
	);

	// initialize editor state button
	guiManager.addTextButton(
		"EDITOR_STATE",
		std::make_shared<gui::TextButton>(
			gui::TextButton(
			90, 680, 250, 50,
			&this->font, "Editor",
			gui::button_info(30,
				sf::Color(70, 70, 70, 0), sf::Color(150, 150, 150, 0), sf::Color(20, 20, 20, 0),
				sf::Color(70, 70, 70, 200), sf::Color(200, 200, 200, 255), sf::Color(20, 20, 20, 50)
			)
		))
	);
	
	// initialize editor state button
	guiManager.addTextButton(
		"EDITOR_STATE",
		std::make_shared<gui::TextButton>(
			gui::TextButton(
			90, 680, 250, 50,
			&this->font, "Editor",
			gui::button_info(30,
				sf::Color(70, 70, 70, 0), sf::Color(150, 150, 150, 0), sf::Color(20, 20, 20, 0),
				sf::Color(70, 70, 70, 200), sf::Color(200, 200, 200, 255), sf::Color(20, 20, 20, 50)
			)
		))
	);
}

MainMenuState::MainMenuState(StateData* state_data) :
	State(state_data) {
	std::cout << "MMSTATE" <<this->stateData->states->size() << std::endl;
	this->initVariables();
	this->initBackground();
	this->initFonts();
	this->initKeybinds();
	this->initButtons();
}

MainMenuState::~MainMenuState() {
	guiManager.~GuiManager();
}

void MainMenuState::updateInput(const float& dt) {
	
}

void MainMenuState::updateButtons() {
	guiManager.update(this->mousePosView, 0.f);

	if (guiManager.imageButtons["GAME_STATE"]->isPressed()) {
		//std::cout << "GAMESTATE" << this->stateData->states->size() << std::endl;
		this->stateData->states->push(new GameState(this->stateData));
		//std::cout << "GAMESTATE" << this->stateData->states->size() << std::endl;
	}

	if (guiManager.textButtons["SETTINGS_STATE"]->isPressed()) {
		this->stateData->states->push(new SettingsState(this->stateData, this->font));
	}

	if (guiManager.textButtons["EDITOR_STATE"]->isPressed()) {
		this->stateData->states->push(new EditorState(this->stateData, this->font));
	}

	if (guiManager.textButtons["EXIT_STATE"]->isPressed()) {
		this->endState();
	}
}

void MainMenuState::update(const float& dt) {
	this->updateMousePositions();
	this->updateInput(dt);

	this->updateButtons();
}

void MainMenuState::renderButtons(sf::RenderTarget& target) {
	guiManager.render(target);
}

void MainMenuState::render(sf::RenderTarget* target) {
	if (!target)
		target = this->stateData->window;

	target->draw(this->background);
	this->renderButtons(*target);
}

