#pragma once

#include "Gui.h"

namespace gui {
	struct GuiManager {
	private:
		/*struct Comparator {
			bool operator()(const std::shared_ptr<gui::UIObject>& a, const std::shared_ptr<gui::UIObject>& b) const
			{
				return a->getZindex() > b->getZindex(); // this sorts in descending order
			}
		};

		std::multimap<std::shared_ptr<gui::UIObject>, std::string, Comparator> flip_map(const std::map<std::string, std::shared_ptr<gui::UIObject>>& src)
		{
			std::multimap<std::shared_ptr<gui::UIObject>, std::string, Comparator> dst;

			// replace this with a lambda function eventually
			for (auto itr = src.begin(); itr != src.end(); ++itr)
			{
				dst.insert({ itr->second, itr->first });
			}

			return dst;
		}*/

		/*template<typename A, typename B>
		std::pair<B, A> flip_pair(const std::pair<A, B>& p)
		{
			return std::pair<B, A>(p.second, p.first);
		}

		template<typename A, typename B>
		std::multimap<B, A, std::greater<B>> flip_map(const std::map<A, B>& src)
		{
			std::multimap<B, A, std::greater<B>> dst;
			std::transform(src.begin(), src.end(), std::inserter(dst, dst.begin()),
				flip_pair<A, B>);
			return dst;
		}*/

		std::map<std::string, sf::Texture> textures;
		std::multimap<uint64_t, std::shared_ptr<gui::UIObject>, std::greater<uint64_t>> sortedElements;

	public:
		//std::unordered_map<std::string, std::shared_ptr<gui::UIObject>> uiObjects;

		std::unordered_map<std::string, std::shared_ptr<gui::Frame>> frames;
		std::unordered_map<std::string, std::shared_ptr<gui::TextLabel>> textLabels;
		std::unordered_map<std::string, std::shared_ptr<gui::Button>> buttons;
		std::unordered_map<std::string, std::shared_ptr<gui::TextButton>> textButtons;
		std::unordered_map<std::string, std::shared_ptr<gui::ImageButton>> imageButtons;
		std::unordered_map<std::string, std::shared_ptr<gui::DropDownList>> dropDownLists;
		std::unordered_map<std::string, std::shared_ptr<gui::TextureSelector>> imageSelectors;

		GuiManager();
		~GuiManager();

		void addFrame(std::string name, float x, float y, uint64_t zindex, float width, float height, const float tileWidth, const sf::Texture& frameTileMap, short unsigned id = 0);
		void addTextLabel(std::string name,float x, float y, uint64_t z_index,
			float width, float height,
			unsigned charSize, sf::Font& font,
			std::string text);
		void addTextButton(std::string name, float x, float y, uint64_t z_index,
			float width, float height,
			sf::Font& font, std::string text, unsigned charSize,
			short unsigned id = 0);
		void addImageButton(
			std::string name, 
			sf::Vector2f pos, uint64_t zindex, sf::Vector2f size,
			sf::Color idleColor, sf::Color hoverColor, sf::Color activeColor,
			sf::Vector2i textureExtent, sf::Texture& actionAtlas
		);
		void addDropDownList();
		void addImageSelector();

		void setTextOfTextLabel(const std::string& name, const std::string& text)
		{
			textLabels[name]->setString(text);
		}

		//void updateFrame(std::string name, sf::Vector2f newPos = V2F_NAN, sf::Vector2f newSize = V2F_NAN);
		//void updateTextObject(std::string name, std::string newText = NULL, sf::Vector2f newPos = V2F_NAN, sf::Vector2f newSize = V2F_NAN);
		//void updateTextButton(std::string name, std::string newText = NULL, sf::Vector2f newPos = V2F_NAN, sf::Vector2f newSize = V2F_NAN);

		void update(const sf::Vector2f& mousePos, const float& dt);
		void render(sf::RenderTarget& target);
	};
}