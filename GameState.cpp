#include "stdafx.h"
#include "GameState.h"

void GameState::initFonts() {
	if (!this->font.openFromFile("Fonts/VERDANA.ttf")) {
		throw("ERROR : MAINMENUSTATE : COULD NOT LOAD FONT");
	}
}

void GameState::initKeybinds() {
	std::ifstream ifs("Config/gamestate_keybinds.ini");

	if (ifs.is_open()) {
		std::string keybind = "";
		std::string key = "";
		while (ifs >> keybind >> key)
			this->keybinds[keybind] = this->stateData->supportedKeys->at(key);
	}

	ifs.close();
}

void GameState::initPauseMenu() {
	this->pmenu = new PauseMenu(this->stateData->gfxSettings->baseResolution, this->font, 8, "MENU_TILE_MAP");
	this->pmenu->addButton("QUIT", 900.f, "Quit");
}

void GameState::initButtons()
{
	gui_manager.addImageButton(
		{ "ENTER_BATTLE",
		{ 100, 680 }, 1, { 512, 108 } },
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		{ 128, 32 }, this->textures["PLAY_BUTTON_ATLAS"]
	);

	auto fn = [&]() {
		std::cout << "Entering" << "\n";
		//std::cout << "GAMESTATE" << this->stateData->states->size() << std::endl;
		InputManager::reset();
		this->stateData->states->push(new BattleState(this->stateData, this->font));
		//std::cout << "GAMESTATE" << this->stateData->states->size() << std::endl;
	};

	gui_manager.imageButtons["ENTER_BATTLE"]->subscribeToPressEvent(fn);

	gui_manager.addTextLabel({ "CURSOR_TEXT", {0.f, 0.f}, 1, {1.f, 1.f} }, 12, this->font, "meow");
}

void GameState::initTextures() {
	if (!this->textures["PLAYER_IDLE"].loadFromFile("Resources/Images/Sprites/the_one_2.png")) {
		throw "ERROR::GAME_STATE::FAILED_TO_LOAD_PLAYER_TEXTURE";
	}

	if (!this->textures["GRASS"].loadFromFile("Resources/Images/Tiles/grass_2.png"))
		throw "ERROR::GAME_STATE::FAILED_TO_LOAD_GRASS_TEXTURE";

	if (!this->textures["PLAY_BUTTON_IDLE"].loadFromFile("Resources/Images/Icons/play_button_idle.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD PLAY_BUTTON_IDLE TEXTURE";

	if (!this->textures["PLAY_BUTTON_ATLAS"].loadFromFile("Resources/Images/Icons/play_button_atlas.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD PLAY_BUTTON_ATLAS TEXTURE";

	if (!this->textures["PLAYER_IDLE_2"].loadFromFile("Resources/Images/Sprites/the_one_white.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD PLAYER_IDLE_2 TEXTURE";

	if (!this->textures["STICKFIGURE_PLACEHOLDER"].loadFromFile("Resources/Images/Sprites/stickfigure_placeholder.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD STICKFIGURE_PLACEHOLDER TEXTURE";

	//if (!this->textures["MENU_TILE_MAP"].loadFromFile("Resources/Images/Icons/menu_tilemap_small.png"))
		//throw "ERROR::GAME_STATE::FAILED TO LOAD MENU_TILE_MAP TEXTURE";
}

void GameState::initTileMap() {
	//this->map = new TileMap(this->stateData->gridSize, 30, 30);
}

void GameState::initPlayers() {
	EntityManager::initNewPlayer("The One", 0, 0, this->textures["PLAYER_IDLE_2"]);
	EntityManager::initNewPlayer("The Two", 0, 0, this->textures["PLAYER_IDLE_2"]);
	EntityManager::initNewPlayer("The Three", 0, 0, this->textures["PLAYER_IDLE_2"]);
	EntityManager::initNewPlayer("The Four", 0, 0, this->textures["PLAYER_IDLE_2"]);

	EntityManager::initPlayerComponent("The One", this->keybinds); 
	EntityManager::init(this->textures["STICKFIGURE_PLACEHOLDER"]);

	//this->player = new Player(0, 0, this->textures["PLAYER_IDLE_2"]);

	Chunker::init(EntityManager::stickfigures);
}

GameState::GameState(StateData* stateData) :
	State(stateData), gui_manager() {
	std::cout << "GAMESTATE" << this->stateData->states->size() << std::endl;

	this->initFonts();
	this->initKeybinds();
	this->initTextures();
	this->initPauseMenu();
	this->initButtons();
	this->initTileMap();
	this->initPlayers();
}

GameState::~GameState() {
	EntityManager::cleanup();
	Chunker::cleanup();

	gui_manager.~GuiManager();

	delete this->pmenu;
	//delete this->player;
	//delete this->chunker;
	delete this->map;
}

void GameState::updateInput(const float& dt) {
	if (InputManager::returnKeyAction(sf::Keyboard::Key(this->keybinds.at("CLOSE"))) == INPUT_PRESSED) {
		if (!this->paused)
			this->pauseState();
		else
			this->unpauseState();
	}

	if (InputManager::returnKeyAction(sf::Keyboard::Key(this->keybinds.at("MOVE_UP"))) == INPUT_HELD) {
		this->stateData->view->move(sf::Vector2f(0.f, -10.f));
	}

	if (InputManager::returnKeyAction(sf::Keyboard::Key(this->keybinds.at("MOVE_DOWN"))) == INPUT_HELD) {
		this->stateData->view->move(sf::Vector2f(0.f, 10.f));
	}

	if (InputManager::returnKeyAction(sf::Keyboard::Key(this->keybinds.at("MOVE_LEFT"))) == INPUT_HELD) {
		this->stateData->view->move(sf::Vector2f(-10.f, 0.f));
	}

	if (InputManager::returnKeyAction(sf::Keyboard::Key(this->keybinds.at("MOVE_RIGHT"))) == INPUT_HELD) {
		this->stateData->view->move(sf::Vector2f(10.f, 0.f));
	}
}

void GameState::updatePlayerInput(const float& dt) {
	if (InputManager::returnMouseButtonAction(sf::Mouse::Button::Right) == INPUT_PRESSED) {
		int id = Chunker::getClosestStickfigureInChunk(this->mousePosView, NULL);

		std::cout << id << "\n";

		if (id != INT_MAX && EntityManager::stickfigures[id] != nullptr) {
			auto pos = EntityManager::stickfigures[id]->getPosition();
			sf::Vector2f size = { 32, 32 };

			if (this->mousePosView.x >= pos.x && this->mousePosView.x < pos.x + size.x &&
				this->mousePosView.y >= pos.y && this->mousePosView.y < pos.y + size.y)
				idLocked = id;
		}
	}


	if (idLocked != INT_MAX && EntityManager::stickfigures[idLocked] != nullptr)
	{
		auto mod = EntityManager::entityModifiers[idLocked];

		std::stringstream ss;
		ss << "Figure ID : " << mod->id << "\n" << "ENERGY : " << mod->phenotypes[ptm_k::ENERGY] << "\n" << "HEALTH : " << mod->phenotypes[ptm_k::HEALTH] << "\n";

		for (int i = 0; i < beh_sign::BEH_END_COUNT; i++) {
			if (mod->behavior_signals[i] == true) {
				ss << "\n" << enumToString::signToString(static_cast<BehaviorSignals>(i));
			}
		}

		gui_manager.textLabels["CURSON_TEXT"]->setString(ss.str());
	}

	if (InputManager::returnKeyAction(sf::Keyboard::Key::Num1) == INPUT_PRESSED) {
		EntityManager::switchPlayer("The One");
	}

	if (InputManager::returnKeyAction(sf::Keyboard::Key::Num2) == INPUT_PRESSED) {
		EntityManager::switchPlayer("The Two");
	}

	gui_manager.textLabels["CURSOR_TEXT"]->reposition(mousePosView.x + 100.f, mousePosView.y - 50.f);
}

void GameState::updateButtons()
{
	gui_manager.update(this->mousePosView, 0.f);
}

void GameState::updatePauseMenuButtons(const float& dt) {
	if (this->pmenu->isButtonPressed("QUIT")) {
		this->endState();
	}
}

void GameState::update(const float& dt) {
	this->updateMousePositions();
	//this->updateKeytime(dt);
	this->updateInput(dt);

	if (!this->paused) {
		this->updatePlayerInput(dt);
		this->updateButtons();

		EntityManager::update(dt);
		Chunker::update(EntityManager::stickfigures);

		//this->player->update(dt);
	}
	else {
		this->pmenu->update(this->mousePosView);
		this->updatePauseMenuButtons(dt);
	}
}

void GameState::renderButtons(sf::RenderTarget& target)
{
	gui_manager.render(target);
}

void GameState::render(sf::RenderTarget* target) {
	if (!target)
		target = this->stateData->renderTexture;

	target->setView(*this->stateData->view);

	//this->map->render(*target);

#ifdef CHUNK_VISIBLE
	Chunker::render(target);
#endif

	EntityManager::render(target);

	this->renderButtons(*this->stateData->rendTexGUI);

	if (this->paused) {
		this->pmenu->render(*this->stateData->rendTexGUI);
	}
}
