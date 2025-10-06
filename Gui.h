#pragma once

enum button_states {
	BTN_IDLE = 0,
	BTN_HOVER,
	BTN_ACTIVE
};

namespace gui {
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

	class UIObject {
	protected:
		sf::RectangleShape shape;

		float xPos;
		float yPos;
		float width;
		float height;

		unsigned int id;
		unsigned int global_z_index;

	public:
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
	public:
		Frame(
			float x, float y, 
			float width, float height, 
			const float tileWidth, 
			sf::Texture& topLeft, sf::Texture& top, sf::Texture& topRight,
			sf::Texture& centerLeft, sf::Texture& center, sf::Texture& centerRight,
			sf::Texture& bottomLeft, sf::Texture& bottom, sf::Texture& bottomRight,
			short unsigned id = 0
		);

		~Frame();

		sf::Vector2f getPosition();
		sf::Vector2f getSize();
		sf::FloatRect getExtent();

		void reposition(float newX, float newY);
		void resize(float newWidth, float newHeight);
		void setColor(sf::Color color);

		void update(const sf::Vector2f& mousePos);
		void render(sf::RenderTarget& target);
	};

	class Button : public UIObject {
	protected:
		short unsigned buttonState;
	public:
		//Accessors
		virtual const bool isPressed() const = 0;
		virtual const short unsigned getID() const {
			return this->id;
		};

		//Modifiers
		virtual void setID(const short unsigned id) = 0;

		virtual void update(const sf::Vector2f& mousePos) = 0;
		virtual void render(sf::RenderTarget& target) = 0;
	};

	class TextButton : public Button {
	private:
		sf::Font* font;
		sf::Text text;

		button_info btnInfo;
	public:
		TextButton(float x, float y, float width, float height,
			sf::Font* font, std::string text,
			button_info info, short unsigned id = 0);
		~TextButton();

		//Accessors
		const bool isPressed() const;
		const std::string getText() const;

		//Modifiers
		void setText(const std::string text);
		void setID(const short unsigned id);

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
		ImageButton(float x, float y, float width, float height,
			sf::Color idleColor, sf::Color hoverColor, sf::Color activeColor,
			sf::Texture& idleTexture, sf::Texture& hoverTexture, sf::Texture& activeTexture,
			short unsigned id = 0);
		~ImageButton();

		//Accessors
		const bool isPressed() const;

		//Modifiers
		void setID(const short unsigned id);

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

	public:
		DropDownList(float x, float y, float width, float height, sf::Font& font, std::string list[], unsigned nrOfElements, unsigned default_index = 0);
		~DropDownList();

		const bool getKeytime();
		const short unsigned& getActiveElementID() const;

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

	public:
		TextureSelector(float x, float y, float width, float height, float gridSize, sf::Texture& buttonText, const sf::Texture& textureSheet);
		~TextureSelector();

		//Accessors
		const bool& getActive() const;
		const sf::IntRect& getTextureRect() const;

		void update(const sf::Vector2f& mousePosWindow);
		void render(sf::RenderTarget& target);
	};
};

