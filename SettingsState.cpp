#include "stdafx.h"
#include "SettingsState.h"

void SettingsState::initVariables() {
	this->modes = sf::VideoMode::getFullscreenModes();
}

void SettingsState::initBackground()
{
	this->background.setSize(
		sf::Vector2f(
			static_cast<float>(this->stateData->window->getSize().x),
			static_cast<float>(this->stateData->window->getSize().y)
		)
	);

	if (!this->bgTex.loadFromFile("Resources/Images/Backgrounds/bg1.JPG"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD BACKGROUND TEXTURE";

	this->background.setTexture(&this->bgTex);
}

void SettingsState::initFonts() {
	if (!this->font.openFromFile("Fonts/VERDANA.ttf")) {
		throw("ERROR : MAINMENUSTATE : COULD NOT LOAD FONT");
	}
}

void SettingsState::initKeybinds() {
	std::ifstream ifs("Config/mainmenustate_keybinds.ini");

	if (ifs.is_open()) {
		std::string keybind = "";
		std::string key = "";
		while (ifs >> keybind >> key)
			this->keybinds[keybind] = this->stateData->supportedKeys->at(key);
	}

	ifs.close();
}

void SettingsState::initGui() {
	gui_manager.addTextButton(
		{ "BACK",
		{1600, 880}, 1, {250, 50} },
		this->font, "Back",
		50
	);

	/*
	gui::button_info(50,
			sf::Color(100, 100, 100, 0), sf::Color(150, 150, 150, 0), sf::Color(20, 20, 20, 0),
			sf::Color(100, 100, 100, 200), sf::Color(200, 200, 200, 255), sf::Color(20, 20, 20, 200)
		)*/

	gui_manager.addTextButton(
		{ "APPLY",
		{1300, 880}, 1, {250, 50} },
		this->font, "Apply",
		50
	);

	/*
			gui::button_info(50,
			sf::Color(100, 100, 100, 0), sf::Color(150, 150, 150, 0), sf::Color(20, 20, 20, 0),
			sf::Color(100, 100, 100, 200), sf::Color(200, 200, 200, 255), sf::Color(20, 20, 20, 200)
		)*/

	auto fn_back = [&]() {
		this->endState();
	};

	auto fn_apply = [&]() {
		this->stateData->gfxSettings->resolution = this->modes[this->dropDownLists["RESOLUTION"]->getActiveElementID()];

		//std::cout << "INDEX : " << this->dropDownLists["RESOLUTION"]->getActiveElementID() << "\n";
		//std::cout << "SIZE X : " << this->modes[this->dropDownLists["RESOLUTION"]->getActiveElementID()].size.x << "\n";
		this->stateData->window->create(this->stateData->gfxSettings->resolution, this->stateData->gfxSettings->title, sf::Style::Default);

		//delete this->stateData->renderTexture;
		//this->stateData->renderTexture = new sf::RenderTexture(this->stateData->gfxSettings->resolution.size);
	};

	this->gui_manager.textButtons["BACK"]->subscribeToPressEvent(fn_back);
	this->gui_manager.textButtons["APPLY"]->subscribeToPressEvent(fn_apply);

	std::vector<std::string> modes_str;
	for (auto& i : this->modes) {
		modes_str.push_back(std::to_string(i.size.x) + 'x' + std::to_string(i.size.y));
	}
	std::string list[] = {"Stickworld", "Miasm", "Worworwu"};
	this->dropDownLists["RESOLUTION"] = new gui::DropDownList("RESOLUTION", 800, 100, 1, 200, 50, font, modes_str.data(), modes_str.size());
}

void SettingsState::initText() {
	this->optionsText.setFont(this->font);
	this->optionsText.setPosition(sf::Vector2f(100.f, 450.f));
	this->optionsText.setCharacterSize(20);
	this->optionsText.setFillColor(sf::Color(255, 255, 255, 200));
	this->optionsText.setString(
		"RESOLUTION CAN'T YOU SEE STUPID!! \n\nFULLSCREEN, bruh \n\nVSYNC, it does something \n\nANTI-ALIASING, also something"
	);
}

SettingsState::SettingsState(StateData* stateData, sf::Font& font)
	: State(stateData), optionsText(font), gui_manager(*stateData->renderTexture) {
	this->initVariables();
	this->initBackground();
	this->initFonts();
	this->initKeybinds();
	this->initGui();
	this->initText();
}

SettingsState::~SettingsState() {
	gui_manager.~GuiManager();

	auto it2 = this->dropDownLists.begin();
	for (it2 = this->dropDownLists.begin(); it2 != this->dropDownLists.end(); ++it2) {
		delete it2->second;
	}

	//delete this->ddl;
}

void SettingsState::updateInput(const float& dt) {

}

void SettingsState::updateGui(const float& dt) {
	gui_manager.update(this->mousePosView, dt);

	for (auto& it : this->dropDownLists) {
		it.second->updateKeytime(dt);
		it.second->update(this->mousePosView);
	}
}

void SettingsState::update(const float& dt) {
	this->updateMousePositions();
	this->updateInput(dt);
	this->updateGui(dt);
}

void SettingsState::renderGui(sf::RenderTarget& target) {
	gui_manager.render(target);

	for (auto& it : this->dropDownLists) {
		it.second->render(gui_manager.renderer);
	}
}

void SettingsState::render(sf::RenderTarget* target) {
	if (!target)
		target = this->stateData->window;

	target->draw(this->background);

	this->renderGui(*target);

	target->draw(this->optionsText);

	//this->ddl->render(*target);
	sf::Text mouseText = sf::Text(this->font);
	mouseText.setPosition({ mousePosView.x, mousePosView.y - 50.f });
	mouseText.setCharacterSize(12);
	std::stringstream ss;
	ss << this->mousePosView.x << " " << mousePosView.y;
	mouseText.setString(ss.str());
	target->draw(mouseText);

}