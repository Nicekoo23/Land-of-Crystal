#pragma once

#include "TweenComp.h"

enum button_states {
	BTN_IDLE = 0,
	BTN_HOVER,
	BTN_ACTIVE
};

namespace gui {
	/*
	struct button_info {
	public:
		unsigned charSize;

		sf::Color idleColor;
		sf::Color hoverColor;
		sf::Color activeColor;

		sf::Color textIdleColor;
		sf::Color textHoverColor;
		sf::Color textActiveColor;

		sf::Color outlineIdleColor;
		sf::Color outlineHoverColor;
		sf::Color outlineActiveColor;

		button_info() {};
		button_info(unsigned charSize, sf::Color idleColor, sf::Color hoverColor, sf::Color activeColor,
			sf::Color textIdleColor, sf::Color textHoverColor, sf::Color textActiveColor,
			sf::Color outlineIdleColor = sf::Color::Transparent, sf::Color outlineHoverColor = sf::Color::Transparent, sf::Color outlineActiveColor = sf::Color::Transparent) {
			this->charSize = charSize;
			this->idleColor = idleColor;
			this->hoverColor = hoverColor;
			this->activeColor = activeColor;

			this->textIdleColor = textIdleColor;
			this->textHoverColor = textHoverColor;
			this->textActiveColor = textActiveColor;

			this->outlineIdleColor = outlineIdleColor;
			this->outlineHoverColor = outlineHoverColor;
			this->outlineActiveColor = outlineActiveColor;
		}

		~button_info() {}
	};
	*/

	class UIObject {
	protected:
		typedef std::function<void(UIObject&, float, float)> func_modifier;

		sf::RectangleShape shape;

		sf::Vector2f position, size;
		uint64_t internal_id, local_id, z_index;

		std::map<std::string, func_modifier> function_map;
		std::unordered_map<std::string, sf::Color> colors;

		std::string name;

		void mapFunctionToString()
		{
			this->function_map["Reposition"] = &UIObject::reposition;
			this->function_map["Resize"] = &UIObject::resize;
		}
		void fabricateId()
		{
			this->internal_id = Randomizer::getRandomNumber();
		}

		virtual void updateTween()
		{
			this->tweenComp->playQueue(0.f);

			if (this->tweenComp->isSameId(this->internal_id) == true)
			{
				this->function_map[this->tweenComp->getTweenedProperty()](*this, this->tweenComp->getValue(), this->tweenComp->getValue());
			}
		};
		virtual void setupDefaultColors() = 0;

	public:
		std::shared_ptr<TweenComp> tweenComp;

		[[nodiscard]] sf::Vector2f getPosition() const
		{
			return this->position;
		}
		[[nodiscard]] sf::Vector2f getSize() const
		{
			return this->size;
		}
		[[nodiscard]] const uint64_t getInternalId() const
		{
			return this->internal_id;
		}
		[[nodiscard]] const uint64_t getLocalId() const
		{
			return this->local_id;
		}
		[[nodiscard]] const uint64_t getZindex() const
		{
			return this->z_index;
		}
		[[nodiscard]] const std::string getName() const
		{
			return this->name;
		}

		virtual void addColor(std::string targetName, sf::Color color)
		{
			this->colors[targetName] = color;
		}

		void setId(const uint64_t id)
		{
			this->local_id = id;
		}

		virtual void reposition(float xPos, float yPos) = 0
		{
			this->shape.setPosition({ xPos, yPos });

			this->position = { xPos, yPos };
		}
		virtual void resize(float width, float height) = 0
		{
			this->shape.setSize({ width, height });

			this->size = { width, height };
		}
		//virtual void recolor(std::string target)

		virtual void update(const sf::Vector2f& mousePos) = 0;
		virtual void render(sf::RenderTarget& target) = 0;
	};

	//////////////////////////////////////////////////////////////////
	/// FRAME
	//////////////////////////////////////////////////////////////////

	class Frame : public UIObject {
	protected:
		sf::Sprite frameTopLeft;
		sf::Sprite frameTop;
		sf::Sprite frameTopRight;
		sf::Sprite frameCenterLeft;
		sf::Sprite frameCenter;
		sf::Sprite frameCenterRight;
		sf::Sprite frameBottomLeft;
		sf::Sprite frameBottom;
		sf::Sprite frameBottomRight;

		float tileWidth;

		virtual void setupDefaultColors()
		{
			colors["FRAME_COLOR"] = sf::Color::White;
		}

	public:
		Frame(
			std::string,
			float x, float y, uint64_t z_index, 
			float width, float height, 
			const float tileWidth, 
			sf::Texture& topLeft, sf::Texture& top, sf::Texture& topRight,
			sf::Texture& centerLeft, sf::Texture& center, sf::Texture& centerRight,
			sf::Texture& bottomLeft, sf::Texture& bottom, sf::Texture& bottomRight,
			short unsigned id = 0
		);

		~Frame();

		sf::FloatRect getExtent();

		void reposition(float newX, float newY);
		void resize(float newWidth, float newHeight);
		void setColor(sf::Color color);

		void update(const sf::Vector2f& mousePos);
		void render(sf::RenderTarget& target);
	};



	class TextLabel : public UIObject
	{
	protected:
		sf::Text text;
		sf::Font& font;
		unsigned charSize;

		virtual void setupDefaultColors()
		{
			this->colors["TEXT_COLOR"] = sf::Color::White;
		}

	public:
		TextLabel(
			std::string,
			float x, float y, uint64_t z_index,
			float width, float height, 
			unsigned charSize, sf::Font& font,
			std::string text);
		~TextLabel();

		void setString(const std::string& text)
		{
			this->text.setString(text);
		}

		void reposition(float newX, float newY);
		void resize(float newWidth, float newHeight);
		void setTextColor(std::string targetColor, sf::Color color);

		void update(const sf::Vector2f& mousePos);
		void render(sf::RenderTarget& target);
	};




	class Button : public UIObject {
	protected:
		short unsigned buttonState;

		virtual void setupDefaultColors()
		{
			colors["IDLE_COLOR"] = sf::Color::White;
			colors["HOVER_COLOR"] = sf::Color::White;
			colors["ACTIVE_COLOR"] = sf::Color::White;

			colors["TEXT_IDLE_COLOR"] = sf::Color::White;
			colors["TEXT_HOVER_COLOR"] = sf::Color::White;
			colors["TEXT_ACTIVE_COLOR"] = sf::Color::White;

			colors["OUTLINE_IDLE_COLOR"] = sf::Color::White;
			colors["OUTLINE_HOVER_COLOR"] = sf::Color::White;
			colors["OUTLINE_ACTIVE_COLOR"] = sf::Color::White;
		}
	public:
		//Accessors
		virtual const bool isPressed() const = 0;

		//Modifiers
		// targetName - the target on which color will be applied
		virtual void addColor(std::string targetName, sf::Color color)
		{
			this->colors[targetName] = color;
		}

		virtual void update(const sf::Vector2f& mousePos) = 0;
		virtual void render(sf::RenderTarget& target) = 0;
	};




	class TextButton : public Button {
	private:
		sf::Text text;
		sf::Font& font;
		unsigned charSize;

		//button_info btnInfo;
	public:
		TextButton(
			std::string, 
			float x, float y, uint64_t z_index,
			float width, float height,
			sf::Font& font, std::string text, unsigned charSize,
			short unsigned id = 0);
		~TextButton();

		//Accessors
		const bool isPressed() const;
		const std::string getText() const;

		//Modifiers
		void reposition(float newX, float newY);
		void resize(float width, float height);

		void setText(const std::string text);

		void update(const sf::Vector2f& mousePos);
		void render(sf::RenderTarget& target);
	};


	//////////////////////////////////////////////////////////////////
	/// IMAGE BUTTON
	//////////////////////////////////////////////////////////////////


	class ImageButton : public Button {
	private:
		sf::Texture& textureIdle;
		sf::Texture& textureHover;
		sf::Texture& textureActive;

		sf::Color idleColor;
		sf::Color hoverColor;
		sf::Color activeColor;

	public:
		ImageButton(
			std::string, 
			float x, float y, uint64_t z_index,
			float width, float height,
			sf::Color idleColor, sf::Color hoverColor, sf::Color activeColor,
			sf::Texture& idleTexture, sf::Texture& hoverTexture, sf::Texture& activeTexture,
			short unsigned id = 0);
		~ImageButton();

		//Accessors
		const bool isPressed() const;

		//Modifiers
		void reposition(float newX, float newY);
		void resize(float width, float height);

		void update(const sf::Vector2f& mousePos);
		void render(sf::RenderTarget& target);
	};


	//////////////////////////////////////////////////////////////////
	/// DROP DOWN LIST
	//////////////////////////////////////////////////////////////////


	class DropDownList : public UIObject {
	private:
		float keytime;
		float keytimeMax;

		sf::Font& font;
		gui::TextButton* activeElement;
		std::vector<gui::TextButton*> list;
		bool showList;

		virtual void setupDefaultColors()
		{
			this->colors["TEXT_COLOR"] = sf::Color::White;
		}
	public:
		DropDownList(
			std::string, 
			float x, float y, uint64_t z_index,
			float width, float height, 
			sf::Font& font, std::string list[], unsigned nrOfElements,
			unsigned default_index = 0);
		~DropDownList();

		const bool getKeytime();
		const short unsigned& getActiveElementID() const;

		void reposition(float newX, float newY);
		void resize(float width, float height);

		void updateKeytime(const float& dt);
		void update(const sf::Vector2f& mousePos);
		void render(sf::RenderTarget& target);
	};


	//////////////////////////////////////////////////////////////////
	/// TEXTURE SELECTOR
	//////////////////////////////////////////////////////////////////


	class TextureSelector : public UIObject {
	private:
		sf::Sprite sheet;
		sf::RectangleShape selector;
		sf::Vector2u mousePosGrid;
		sf::IntRect textRect;

		float gridSize;
		bool active;
		bool hidden;

		gui::ImageButton* hide_btn;

		virtual void setupDefaultColors()
		{
			this->colors["TEXT_COLOR"] = sf::Color::White;
		}
	public:
		TextureSelector(
			std::string, 
			float x, float y, uint64_t z_index,
			float width, float height, float gridSize, 
			sf::Texture& buttonText, const sf::Texture& textureSheet);
		~TextureSelector();

		//Accessors
		const bool& getActive() const;
		const sf::IntRect& getTextureRect() const;

		void reposition(float newX, float newY);
		void resize(float width, float height);

		void update(const sf::Vector2f& mousePosWindow);
		void render(sf::RenderTarget& target);
	};
};

