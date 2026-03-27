#include "stdafx.h"
#include "MainMenuState.h"

void MainMenuState::initVariables() {

}

void MainMenuState::initBackground()
{
	this->background.setSize(
		sf::Vector2f(
			static_cast<float>(this->stateData->gfxSettings->baseResolution.size.x), 
			static_cast<float>(this->stateData->gfxSettings->baseResolution.size.y)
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
	if (!this->font.openFromFile("Fonts/clrsnsbld.ttf")) {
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
	this->guiLib = gui2::GuiLib();

	guiLib.createFrame(
		"TestFrame",
		{ 100, 480 },
		3,
		{ 300.f, 100.f },
		8,
		*ResourceRegistry::getTextureAtlas("MENU_TILE_MAP")
	);

	guiLib.createFrame(
		"TestFrame2",
		{ 150, 500 },
		4,
		{ 300.f, 100.f },
		8,
		*ResourceRegistry::getTextureAtlas("MENU_TILE_MAP")
	);

	guiLib.createFrame(
		"TestFrame3",
		{ 100, 480 },
		5,
		{ 300.f, 100.f },
		8,
		*ResourceRegistry::getTextureAtlas("MENU_TILE_MAP")
	);

	guiLib.createFrame(
		"TestFrame4",
		{ 100, 480 },
		6,
		{ 300.f, 100.f },
		8,
		*ResourceRegistry::getTextureAtlas("MENU_TILE_MAP")
	);

	guiLib.createFrame(
		"TestFrame5",
		{ 100, 480 },
		7,
		{ 300.f, 100.f },
		8,
		*ResourceRegistry::getTextureAtlas("MENU_TILE_MAP")
	);

	guiLib.createButton(
		"TestButton1",
		{ 100, 480 },
		8,
		{ 300.f, 100.f }
	);

	auto CLICK_FUNC = [&]() {
		std::cout << "TESTBUTTON1 PRESSED!\n";
	};

	guiLib.wid_container.button_widgets["TestButton1"].second->subscribeToPressEvent(CLICK_FUNC);



	std::string str = "Amon, The World Destroyer. |Stats : ATK 18 DEF 16 HP 10,000. Abilities : Limitless Magic Charge, Durability Sensing, Cosmic Orb. Amon is the most powerful being known in the Stickverse as of Season 3. He claimed the lives of Rolph Dundgren, Justice, and Ava. He was defeated by the combined effort of them, Lolph Dundgren and The One";
	float charSize = 16.f;

	guiLib.createTextLabel(
		"TestLabel",
		{ 120, 490 },
		22,
		{ 300.f, 300.f },
		charSize,
		this->font,
		str
	);

	guiLib.wid_container.text_label_widgets["TestLabel"].second->setAlignment(gui2::CENTER_ALIGNMENT, gui2::CENTER_ALIGNMENT);

	guiLib.createFrame(
		"LabelFrame",
		{ 120, 490 },
		21,
		{ 300.f, 300.f },
		8,
		*ResourceRegistry::getTextureAtlas("MENU_TILE_MAP")
	);

	guiLib.makeOwnership(
		guiLib.wid_container.frame_widgets["LabelFrame"].first,
		guiLib.wid_container.text_label_widgets["TestLabel"].first
	);

	guiLib.createList(
		"TestList",
		{ 400.f, 300.f },
		2,
		{ 600.f, 300.f },
		10.f, 10.f,
		50.f, 50.f
	);

	guiLib.createFrame(
		"TestListBase",
		{ 400.f, 300.f },
		2,
		{ 600.f, 300.f },
		8,
		*ResourceRegistry::getTextureAtlas("MENU_TILE_MAP")
	);

	guiLib.makeOwnership(
		guiLib.wid_container.frame_widgets["TestListBase"].first,
		guiLib.wid_container.list_widgets["TestList"].first
	);

	guiLib.makeOwnership(
		guiLib.wid_container.list_widgets["TestList"].first,
		guiLib.wid_container.frame_widgets["TestFrame"].first
	);

	guiLib.makeOwnership(
		guiLib.wid_container.list_widgets["TestList"].first,
		guiLib.wid_container.button_widgets["TestButton1"].first
	);

	guiLib.makeOwnership(
		guiLib.wid_container.list_widgets["TestList"].first,
		guiLib.wid_container.frame_widgets["TestFrame2"].first
	);

	guiLib.makeOwnership(
		guiLib.wid_container.list_widgets["TestList"].first,
		guiLib.wid_container.frame_widgets["TestFrame3"].first
	);

	guiLib.makeOwnership(
		guiLib.wid_container.list_widgets["TestList"].first,
		guiLib.wid_container.frame_widgets["TestFrame4"].first
	);

	guiLib.makeOwnership(
		guiLib.wid_container.list_widgets["TestList"].first,
		guiLib.wid_container.frame_widgets["TestFrame5"].first
	);

	int i = 0;

	for (i; i <= 40; ++i)
	{
		std::string first_id = "TestFrame_";
		std::string second_id = std::to_string(i);

		guiLib.createFrame(
			first_id + second_id,
			{ 400.f, 300.f },
			2,
			{ 600.f, 300.f },
			8,
			*ResourceRegistry::getTextureAtlas("MENU_TILE_MAP")
		);

		guiLib.makeOwnership(
			guiLib.wid_container.list_widgets["TestList"].first,
			guiLib.wid_container.frame_widgets[first_id + second_id].first
		);
	}

	// initialize game state button
	guiManager.addImageButton(
		{ "GAME_STATE",
		{ 100, 480 }, 1, { 512, 108 } },
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		{ 128, 32 },
		this->textures["PLAY_BUTTON_ATLAS"]
	);

	// initialize setting state button
	guiManager.addTextButton(
		{ "SETTINGS_STATE",
		{100, 580}, 1, {250, 50} },
		this->font, "Settings",
		12
	);

	/*
	gui::button_info(30,
				sf::Color(70, 70, 70, 0), sf::Color(150, 150, 150, 0), sf::Color(20, 20, 20, 0),
				sf::Color(70, 70, 70, 200), sf::Color(200, 200, 200, 255), sf::Color(20, 20, 20, 50)
			)*/

	// initialize exit state button
	guiManager.addTextButton(
		{ "EXIT_STATE",
		{90, 880}, 1, {250, 50} },
		this->font, "Exit",
		12
	);

	/*
	gui::button_info(30,
				sf::Color(100, 100, 100, 0), sf::Color(150, 150, 150, 0), sf::Color(20, 20, 20, 0),
				sf::Color(100, 100, 100, 200), sf::Color(200, 200, 200, 255), sf::Color(20, 20, 20, 200)
			)*/

	// initialize editor state button
	guiManager.addTextButton(
		{ "EDITOR_STATE",
		{90, 680}, 1, {250, 50} },
		this->font, "Editor",
		12
	);

	std::cout << "PRE DONE" << "\n";

	auto fn_game = [&]() {
		InputManager::reset();
		this->stateData->states->push(new GameState(this->stateData));
	};

	auto fn_setting = [&]() {
		InputManager::reset();
		this->stateData->states->push(new SettingsState(this->stateData, this->font));
	};

	auto fn_editor = [&]() {
		InputManager::reset();
		this->stateData->states->push(new EditorState(this->stateData, this->font));
	};

	auto fn_end = [&]() {
		this->endState();
	};

	guiManager.imageButtons["GAME_STATE"]->subscribeToPressEvent(fn_game);

	std::cout << "GAME BUTTON DONE" << "\n";

	guiManager.textButtons["SETTINGS_STATE"]->subscribeToPressEvent(fn_setting);

	std::cout << "SETTING BUTTON DONE" << "\n";

	guiManager.textButtons["EDITOR_STATE"]->subscribeToPressEvent(fn_editor);
	guiManager.textButtons["EXIT_STATE"]->subscribeToPressEvent(fn_end);

	std::cout << "FIRST DONE" << "\n";

	/*
	gui::button_info(30,
				sf::Color(70, 70, 70, 0), sf::Color(150, 150, 150, 0), sf::Color(20, 20, 20, 0),
				sf::Color(70, 70, 70, 200), sf::Color(200, 200, 200, 255), sf::Color(20, 20, 20, 50)
			)*/

	/*
	gui::button_info(30,
				sf::Color(70, 70, 70, 0), sf::Color(150, 150, 150, 0), sf::Color(20, 20, 20, 0),
				sf::Color(70, 70, 70, 200), sf::Color(200, 200, 200, 255), sf::Color(20, 20, 20, 50)
			)*/
}

MainMenuState::MainMenuState(StateData* state_data) :
	State(state_data), guiManager() {
	std::cout << "MAIN MENU STATE " <<this->stateData->states->size() << "\n";

	this->initVariables();
	this->initBackground();
	this->initFonts();
	this->initKeybinds();

	std::cout << "init buttons" << "\n";

	this->initButtons();
}

MainMenuState::~MainMenuState() {
	guiManager.~GuiManager();
}

void MainMenuState::updateInput(const float& dt) {
	
}

void MainMenuState::updateButtons() {
	guiManager.update(this->mousePosView, 0.f);
	guiLib.update(this->mousePosView);
}

void MainMenuState::update(const float& dt) {
	this->updateMousePositions();
	this->updateInput(dt);

	if (InputManager::returnMouseButtonAction(sf::Mouse::Button::Right) == INPUT_HELD)
	{
		//guiLib.getWidget<gui2::FrameWidget>("LabelFrame").second->reposition(this->mousePosView.x, this->mousePosView.y);
		guiLib.wid_container.frame_widgets["LabelFrame"].second->reposition(this->mousePosView.x, this->mousePosView.y);
		guiLib.wid_container.frame_widgets["TestListBase"].second->reposition(this->mousePosView.x, this->mousePosView.y);
	}

	if (InputManager::returnKeyAction(sf::Keyboard::Key::C) == INPUT_PRESSED)
	{
		auto width = Randomizer::getRandomNumber() % 1000;
		auto height = Randomizer::getRandomNumber() % 500;

		guiLib.wid_container.frame_widgets["LabelFrame"].second->resize(width, height);
		guiLib.wid_container.text_label_widgets["TestLabel"].second->resize(width, height);
	}

	if (InputManager::returnKeyAction(sf::Keyboard::Key::V) == INPUT_PRESSED)
	{
		guiLib.destroyWidget(guiLib.wid_container.list_widgets["TestList"].first);
	}

	this->updateButtons();
}

void MainMenuState::renderButtons(sf::RenderTarget& target) {
	guiManager.render(target);
	guiLib.render(target);
}

void MainMenuState::render(sf::RenderTarget* target) {
	if (!target)
		target = this->stateData->renderTexture;

	target->setView(*this->stateData->view);

	target->draw(this->background);
	this->renderButtons(*target);
}

