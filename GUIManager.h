#pragma once

#include "Gui.h"

namespace gui {
	struct GuiManager {
	private:
		std::map<std::string, sf::Texture> textures;
	public:
		std::unordered_map<std::string, std::shared_ptr<gui::UIObject>> uiObjects;
		std::unordered_map<std::string, std::shared_ptr<gui::Frame>> frames;
		std::unordered_map<std::string, std::shared_ptr<sf::Text>> textObjects;
		std::unordered_map<std::string, std::shared_ptr<gui::Button>> buttons;
		std::unordered_map<std::string, std::shared_ptr<gui::TextButton>> textButtons;
		std::unordered_map<std::string, std::shared_ptr<gui::ImageButton>> imageButtons;
		std::map<std::string, std::shared_ptr<gui::DropDownList>> dropDownLists;
		std::map<std::string, std::shared_ptr<gui::TextureSelector>> imageSelectors;

		GuiManager();
		~GuiManager();

		void addFrame(std::string name, float x, float y, float width, float height, const float tileWidth, const sf::Texture& frameTileMap, short unsigned id = 0);
		void addTextObject(std::string name, std::string text, sf::Font& font, unsigned int charSize, sf::Vector2f pos, sf::Vector2f scale, sf::Color textColor);
		void addButton(std::string name, std::shared_ptr<gui::Button> button);
		void addTextButton(std::string name, std::shared_ptr<gui::TextButton> textbutton);
		void addImageButton(
			std::string name, 
			sf::Vector2f pos, sf::Vector2f size,
			sf::Color idleColor, sf::Color hoverColor, sf::Color activeColor,
			sf::Vector2i textureExtent, sf::Texture& actionAtlas
		);
		void addDropDownList();
		void addImageSelector();

		//void updateFrame(std::string name, sf::Vector2f newPos = V2F_NAN, sf::Vector2f newSize = V2F_NAN);
		//void updateTextObject(std::string name, std::string newText = NULL, sf::Vector2f newPos = V2F_NAN, sf::Vector2f newSize = V2F_NAN);
		//void updateTextButton(std::string name, std::string newText = NULL, sf::Vector2f newPos = V2F_NAN, sf::Vector2f newSize = V2F_NAN);

		void update(const sf::Vector2f& mousePos, const float& dt);
		void render(sf::RenderTarget& target);
	};
}