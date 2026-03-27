#include "stdafx.h"
#include "PauseMenu.h"

PauseMenu::PauseMenu(sf::VideoMode& baseResolution, sf::Font& font, const float& tileWidth, const std::string frameMapName)
	: font(font), menu_text(font), gui_manager() {
	this->background.setSize(
		sf::Vector2f(
			static_cast<float>(baseResolution.size.x),
			static_cast<float>(baseResolution.size.y)
		)
	);

	this->background.setFillColor(sf::Color(20, 20, 20, 100));

	gui_manager.addFrame(
		{ "PAUSE_MENU_FRAME",
		{static_cast<float>(baseResolution.size.x) / 2.f - static_cast<float>(baseResolution.size.x) / 8.f, 30.f},
		1,
		{static_cast<float>(baseResolution.size.x) / 4.f,
		static_cast<float>(baseResolution.size.y) - 90.f} },
		tileWidth,
		frameMapName
	);

	gui_manager.frames["PAUSE_MENU_FRAME"]->recolor(sf::Color(255, 255, 255, 200));

	this->menu_text.setFillColor(sf::Color(255, 255, 255, 200));
	this->menu_text.setCharacterSize(30);
	this->menu_text.setString("PAUSED");
	this->menu_text.setPosition(
		{ 
			gui_manager.frames["PAUSE_MENU_FRAME"]->getPosition().x +
			gui_manager.frames["PAUSE_MENU_FRAME"]->getSize().x / 2.f - this->menu_text.getGlobalBounds().size.x / 2.f,
			gui_manager.frames["PAUSE_MENU_FRAME"]->getPosition().y + 20.f
		}
	);
}

PauseMenu::~PauseMenu() {
	gui_manager.~GuiManager();
}

//std::unordered_map<std::string, std::shared_ptr<gui::Button>>& PauseMenu::getButtons() {
	//return this->gui_manager.buttons;
//}

const bool PauseMenu::isButtonPressed(const std::string name) {
	return buttonPressed;
}

void PauseMenu::addButton(const std::string name, float y, const std::string text) {
	float width = 250.f;
	float height = 50.f;
	float x = gui_manager.frames["PAUSE_MENU_FRAME"]->getPosition().x + gui_manager.frames["PAUSE_MENU_FRAME"]->getSize().x / 2.f - width / 2.f;

	gui_manager.addTextButton(
		{ name,
		{x, y}, 1, {width, height} },
		this->font, text,
		12
	);


	auto func = [&]() {
		this->buttonPressed = true;
	};

	gui_manager.textButtons[name]->subscribeToPressEvent(func);

	/*
	gui::button_info(
				20,
				sf::Color(70, 70, 70, 0), sf::Color(150, 150, 150, 0), sf::Color(20, 20, 20, 0),
				sf::Color(70, 70, 70, 200), sf::Color(200, 200, 200, 255), sf::Color(20, 20, 20, 50))
			)*/
}

void PauseMenu::update(const sf::Vector2f& mousePos) {
	gui_manager.update(mousePos, 0.f);
}

void PauseMenu::render(sf::RenderTarget& target) {
	target.draw(background);
	
	gui_manager.render(target);

	target.draw(menu_text);
}
