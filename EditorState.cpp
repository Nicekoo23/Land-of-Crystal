#include "stdafx.h"
#include "EditorState.h"

void EditorState::initVariables() {
	this->textureRect = sf::IntRect(
		{ 0, 0 },
		{ static_cast<int>(this->stateData->gridSize),
		static_cast<int>(this->stateData->gridSize) }
	);
}

void EditorState::initBackground()
{
	if (!this->textures["PLAY_BUTTON_IDLE"].loadFromFile("Resources/Images/Icons/play_button_idle.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD PLAY_BUTTON_IDLE TEXTURE";

	if (!this->textures["PLAY_BUTTON_HOVER"].loadFromFile("Resources/Images/Icons/play_button_hover.png"))
		std::cout << "ERROR::MAIN_MENU_STATE::FAILED TO LOAD PLAY_BUTTON_HOVER TEXTURE";

	if (!this->textures["TILE_EDIT_ICON"].loadFromFile("Resources/Images/Tiles/icon_tileedit.png"))
		std::cout << "ERROR::MAIN_MENU_STATE::FAILED TO LOAD TILE_EDIT_ICON TEXTURE";

	if (!this->textures["SAVE_BUTTON_ICON"].loadFromFile("Resources/Images/Tiles/save_button.png"))
		std::cout << "ERROR::MAIN_MENU_STATE::FAILED TO LOAD TILE_EDIT_ICON TEXTURE";

	if (!this->textures["TEST"].loadFromFile("Resources/Images/Tiles/test_sprite.png"))
		std::cout << "ERROR::MAIN_MENU_STATE::FAILED TO LOAD TILE_EDIT_ICON TEXTURE";

	if (!this->textures["MENU_TILE_MAP"].loadFromFile("Resources/Images/Icons/menu_tilemap_small.png"))
		throw "ERROR::GAME_STATE::FAILED TO LOAD MENU_TILE_MAP TEXTURE";
}

void EditorState::initFonts() {
	if (!this->font.openFromFile("Fonts/VERDANA.ttf")) {
		throw("ERROR : EDITOR_STATE : COULD NOT LOAD FONT");
	}
}

void EditorState::initKeybinds() {
	std::ifstream ifs("Config/editorstate_keybinds.ini");

	if (ifs.is_open()) {
		std::string keybind = "";
		std::string key = "";
		while (ifs >> keybind >> key)
			this->keybinds[keybind] = this->stateData->supportedKeys->at(key);
	}

	ifs.close();
}

void EditorState::initGui() {
	gui_manager.addTextLabel({ "CURSOR_TEXT", {0.0f, 0.0f}, 1, {1.f, 1.f} }, 12, this->font, "meow");

	/*this->buttons["SAVE_BUTTON"] = new gui::ImageButton(
		20, 104, 64, 64,
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		this->textures["SAVE_BUTTON_ICON"], this->textures["SAVE_BUTTON_ICON"], this->textures["SAVE_BUTTON_ICON"]
	);

	this->buttons["SAVE_BUTTON2"] = new gui::ImageButton(
		20, 188, 64, 64,
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		this->textures["SAVE_BUTTON_ICON"], this->textures["SAVE_BUTTON_ICON"], this->textures["SAVE_BUTTON_ICON"]
	);

	this->buttons["SAVE_BUTTON3"] = new gui::ImageButton(
		20, 272, 64, 64,
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		this->textures["SAVE_BUTTON_ICON"], this->textures["SAVE_BUTTON_ICON"], this->textures["SAVE_BUTTON_ICON"]
	);

	this->buttons["SAVE_BUTTON4"] = new gui::ImageButton(
		20, 356, 64, 64,
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		this->textures["SAVE_BUTTON_ICON"], this->textures["SAVE_BUTTON_ICON"], this->textures["SAVE_BUTTON_ICON"]
	);

	this->buttons["SAVE_BUTTON5"] = new gui::ImageButton(
		20, 440, 64, 64,
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		this->textures["SAVE_BUTTON_ICON"], this->textures["SAVE_BUTTON_ICON"], this->textures["SAVE_BUTTON_ICON"]
	);*/

	this->selectorRect.setSize(sf::Vector2f(this->stateData->gridSize, this->stateData->gridSize));
	this->selectorRect.setFillColor(sf::Color::Transparent);
	this->selectorRect.setOutlineThickness(1.f);
	this->selectorRect.setOutlineColor(sf::Color::Cyan);

	//std::cout << this->tileMap->getTileSheet()->isRepeated() << "\n";
	this->texSelector = new gui::TextureSelector("SELECTOR", 100.f, 50.f, 1, 384.f, 384.f, this->stateData->gridSize, this->textures["TILE_EDIT_ICON"], *this->tileMap->getTileSheet());
}

void EditorState::initPauseMenu() {
	this->pmenu = new PauseMenu(this->stateData->gfxSettings->baseResolution, this->font, 8, this->textures["MENU_TILE_MAP"], *this->stateData->renderTexture);
	this->pmenu->addButton("QUIT", 900.f, "Quit");
}

void EditorState::initTileMap() {
	this->tileMap = new TileMap(this->stateData->gridSize, 32, 32);
	this->tileMap->addTile(10, 10, 1, 64.f, 128.f, this->textures["TEST"], sf::IntRect({ 0, 0 }, { 64, 128 }));
}

EditorState::EditorState(StateData* stateData, sf::Font& font) :
	State(stateData), gui_manager(*stateData->renderTexture) {
	this->initVariables();
	this->initBackground();
	this->initFonts();
	this->initKeybinds();
	this->initTileMap();
	this->initGui();
	this->initPauseMenu();
}

EditorState::~EditorState() {
	gui_manager.~GuiManager();

	delete this->pmenu;

	delete this->tileMap;

	delete this->texSelector;
}

void EditorState::updateInput(const float& dt) {
	if (InputManager::returnKeyAction(sf::Keyboard::Key(this->keybinds.at("CLOSE"))) == INPUT_PRESSED) {
		if (!this->paused)
			this->pauseState();
		else
			this->unpauseState();
	}
}

void EditorState::updateEditorInput(const float& dt) {
	if (InputManager::returnMouseButtonAction(sf::Mouse::Button::Left) == INPUT_PRESSED) {
		if (!this->texSelector->getActive()) {
			this->tileMap->addTile(this->mousePosGrid.x, this->mousePosGrid.y, 0, this->textureRect);
		}
		else {
			this->textureRect = this->texSelector->getTextureRect();
		}
	}
	else if (InputManager::returnMouseButtonAction(sf::Mouse::Button::Right) == INPUT_PRESSED) {
		if (!this->texSelector->getActive()) {
			this->tileMap->removeTile(this->mousePosGrid.x, this->mousePosGrid.y, 0);
		}
		else {

		}
	}

	/*if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) && this->getKeyTime()) {
		if (this->textureRect.left < 128.f) {
			this->textureRect.left += 64.f;
			this->textureRect.width = this->stateData->gridSize;
		}
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) && this->getKeyTime()) {
		if (this->textureRect.left > 0.f) {
			this->textureRect.left -= 64.f;
		}
	}*/
}

void EditorState::updateButtons() {
	
}

void EditorState::updateGui() {
	gui_manager.update(this->mousePosView, 0.f);

	this->texSelector->update(sf::Vector2f(this->mousePosWindow));

	if (!this->texSelector->getActive()) {
		this->selectorRect.setPosition(
			{ this->mousePosGrid.x * this->stateData->gridSize,
			this->mousePosGrid.y * this->stateData->gridSize }
		);
	}

	std::stringstream ss;
	ss << this->mousePosView.x << " " << mousePosView.y << "\n" << this->textureRect.position.x << " " << this->textureRect.position.y;

	gui_manager.textLabels["CURSON_TEXT"]->setString(ss.str());
	gui_manager.textLabels["CURSON_TEXT"]->reposition(mousePosView.x + 100.f, mousePosView.y - 50.f);
}

void EditorState::updatePauseMenuButtons(const float& dt) {
	if (this->pmenu->isButtonPressed("QUIT")) {
		this->endState();
	}
}

void EditorState::update(const float& dt) {
	this->updateMousePositions();
	//this->updateKeytime(dt);
	this->updateInput(dt);

	if (!this->paused) {
		this->updateGui();
		this->updateButtons();
		this->updateEditorInput(dt);
	}
	else {
		this->pmenu->update(this->mousePosView);
		this->updatePauseMenuButtons(dt);
	}
}

void EditorState::renderButtons(sf::RenderTarget& target) {
	gui_manager.render(target);
}

void EditorState::renderGui(sf::RenderTarget& target) {
	if (!this->texSelector->getActive())
		target.draw(this->selectorRect);
	
	this->texSelector->render(gui_manager.renderer);

	//target.draw(this->cursorText);
}

void EditorState::render(sf::RenderTarget* target) {
	if (!target)
		target = this->stateData->window;

	this->tileMap->render(*target);

	this->renderGui(*target);
	this->renderButtons(*target);

	if (this->paused) {
		this->pmenu->render(*target);
	}
}