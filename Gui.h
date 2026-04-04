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

	class GuiRenderer
	{
		std::multimap<float, sf::Drawable*> drawables;
		//sf::RenderTarget& target;

	public:

		GuiRenderer() {};

		void addToRender(float zindex, sf::Drawable* toDraw)
		{
			drawables.insert({ zindex, toDraw });
		}

		void render(sf::RenderTarget& target)
		{
			for (auto itr : drawables)
				target.draw(*itr.second);

			drawables.clear();
		}
	};

	//typedef std::variant<float, sf::Vector2f, sf::Vector3f, sf::Color, std::string> vrnt;
	//typedef std::function<void(std::string, float, sf::Vector2f, sf::Vector3f, sf::Color)> mod_fn;

	struct Delegate
	{
		std::function<void()> onCreate;
		std::function<void()> onUpdate;
		std::function<void()> onTweenUpdate;
		std::function<void()> onTweenFinished;
		std::function<void()> onRender;
		std::function<void()> onDestroy;
	};

	struct ButtonDelegate : public Delegate
	{
		std::function<void()> onPress;
		std::function<void()> onHover;
	};

	class UIObject {
		friend class GuiManager;
	protected:
		typedef std::function<void(UIObject&, float, float)> func_modifier;

		sf::RectangleShape shape;

		sf::Vector2f position, size;
		uint64_t internal_id, z_index;

		Delegate eventCallbacks;

		std::unordered_map<std::string, func_modifier> function_map;
		std::unordered_map<std::string, sf::Color> colors;

		//std::string name;

		void mapFunctionToString()
		{
			this->function_map["Reposition"] = &UIObject::reposition;
			this->function_map["Resize"] = &UIObject::resize;
		}
		void fabricateId()
		{
			this->internal_id = Randomizer::getRandomNumber();
		}

		virtual void setupDefaultColors() = 0;

		virtual void useTweenValues()
		{
			if (!this->tweenComp->isPlaying())
				return;

			auto vals = this->tweenComp->getCurrentValues();
			size_t valSize = vals.size();

			if (vals.size() >= 2)
			{
				// Position
				// 0 = x, 1 = y
				if (vals.at(0) != (float)INT_MAX && vals.at(1) != (float)INT_MAX)
				{
					this->position = { vals.at(0), vals.at(1) };
					this->shape.setPosition({ vals.at(0), vals.at(1) });
				}
			}
			if (vals.size() >= 4)
			{
				// Size
				// 2 = x, 3 = y
				if (vals.at(2) != (float)INT_MAX && vals.at(3) != (float)INT_MAX)
				{
					this->size = { vals.at(2), vals.at(3) };
					this->shape.setScale({ vals.at(2), vals.at(3) });
				}
			}
			if (vals.size() >= 8)
			{
				// Color
				// 4 = r, 5 = g, 6 = b, 7 = a
				if (vals.at(4) != (float)INT_MAX && vals.at(5) != (float)INT_MAX && vals.at(6) != (float)INT_MAX && vals.at(7) != (float)INT_MAX)
				{
					this->shape.setFillColor({ (uint8_t)vals.at(4), (uint8_t)vals.at(5), (uint8_t)vals.at(6), (uint8_t)vals.at(7) });
				}
			}
		}
		virtual void updateTween()
		{
			this->tweenComp->playQueue(0.f);
			this->useTweenValues();
		};
	public:
		bool disabled = false;
		std::shared_ptr<twn::TweenComp> tweenComp;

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
		[[nodiscard]] const uint64_t getZindex() const
		{
			return this->z_index;
		}

		void subscribeToRenderEvent(std::function<void()> onRender)
		{
			this->eventCallbacks.onRender = onRender;
		}
		void subscribeToCreateEvent(std::function<void()> onCreate)
		{
			this->eventCallbacks.onCreate = onCreate;
		}
		void subscribeToUpdateEvent(std::function<void()> onUpdate)
		{
			this->eventCallbacks.onUpdate = onUpdate;
		}
		void subscribeToTweenUpdateEvent(std::function<void()> onTweenUpdate)
		{
			this->eventCallbacks.onTweenUpdate = onTweenUpdate;
		}
		void subscribeToTweenFinishedEvent(std::function<void()> onTweenFinished)
		{
			this->eventCallbacks.onTweenFinished = onTweenFinished;
		}
		void subscribeToDestroyEvent(std::function<void()> onDestroy)
		{
			this->eventCallbacks.onDestroy = onDestroy;
		}

		virtual void addColor(std::string targetName, sf::Color color)
		{
			this->colors[targetName] = color;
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
		virtual void recolor(sf::Color color) = 0
		{
			this->shape.setFillColor(color);
		}

		virtual void update(const sf::Vector2f& mousePos) = 0;
		virtual void render(gui::GuiRenderer& target) = 0;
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
			float x, float y, uint64_t z_index, 
			float width, float height, 
			const float tileWidth, 
			tex::TextureAtlas& atlas,
			short unsigned id = 0
		);

		~Frame();

		sf::FloatRect getExtent();

		void reposition(float newX, float newY);
		void resize(float newWidth, float newHeight);
		void recolor(sf::Color color);

		void update(const sf::Vector2f& mousePos);
		void render(gui::GuiRenderer& target);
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
		void recolor(sf::Color color);
		void setTextColor(std::string targetColor, sf::Color color);

		void update(const sf::Vector2f& mousePos);
		void render(gui::GuiRenderer& target);
	};



	class TextFrame : public UIObject
	{
	protected:
		gui::Frame frame;
		gui::TextLabel label;

		const float tileWidth;

		virtual void setupDefaultColors()
		{
			colors["FRAME_COLOR"] = sf::Color::White;
			colors["TEXT_COLOR"] = sf::Color::Black;
		}
	public:
		TextFrame(
			float x, float y, uint64_t z_index,
			float width, float height,
			unsigned charSize, sf::Font& font, std::string text,
			const float tileWidth,
			tex::TextureAtlas& atlas);
		~TextFrame();

		void setString(const std::string& text) { this->label.setString(text); };
		void reposition(float newX, float newY);
		void resize(float newWidth, float newHeight);
		void recolor(sf::Color color);

		void update(const sf::Vector2f& mousePos);
		void render(gui::GuiRenderer& target);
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

		ButtonDelegate eventCallbacks;
	public:
		virtual ~Button() {};

		//Modifiers
		// targetName - the target on which color will be applied
		virtual void setColor(std::string targetName, sf::Color color)
		{
			this->colors[targetName] = color;
		}

		void subscribeToPressEvent(std::function<void()> onPress)
		{
			this->eventCallbacks.onPress = onPress;
		}
		void subscribeToHoverEvent(std::function<void()> onHover)
		{
			this->eventCallbacks.onHover = onHover;
		}

		virtual void update(const sf::Vector2f& mousePos) = 0;
		virtual void render(gui::GuiRenderer& target) = 0;
	};




	class TextButton : public Button {
	private:
		sf::Text text;
		sf::Font& font;
		unsigned charSize;

		//button_info btnInfo;
	public:
		TextButton(
			float x, float y, uint64_t z_index,
			float width, float height,
			sf::Font& font, std::string text, unsigned charSize,
			short unsigned id = 0);
		~TextButton();

		//Accessors
		const std::string getText() const;

		//Modifiers
		void reposition(float newX, float newY);
		void resize(float width, float height);
		void recolor(sf::Color color);
		void setText(const std::string text);

		void update(const sf::Vector2f& mousePos);
		void render(gui::GuiRenderer& target);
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
			float x, float y, uint64_t z_index,
			float width, float height,
			sf::Color idleColor, sf::Color hoverColor, sf::Color activeColor,
			sf::Texture& idleTexture, sf::Texture& hoverTexture, sf::Texture& activeTexture,
			short unsigned id = 0);
		~ImageButton();

		//Accessors

		//Modifiers
		void reposition(float newX, float newY);
		void resize(float width, float height);
		void recolor(sf::Color color);

		void update(const sf::Vector2f& mousePos);
		void render(gui::GuiRenderer& target);
	};


	//////////////////////////////////////////////////////////////////
	/// DROP DOWN LIST
	//////////////////////////////////////////////////////////////////


	class DropDownList : public UIObject {
	private:
		float keytime;
		float keytimeMax;

		short unsigned id;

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
			float x, float y, uint64_t z_index,
			float width, float height, 
			sf::Font& font, std::string list[], unsigned nrOfElements,
			unsigned default_index = 0);
		~DropDownList();

		const bool getKeytime();
		const short unsigned& getActiveElementID() const;

		void reposition(float newX, float newY);
		void resize(float width, float height);
		void recolor(sf::Color color);

		void updateKeytime(const float& dt);
		void update(const sf::Vector2f& mousePos);
		void render(gui::GuiRenderer& target);
	};


	//////////////////////////////////////////////////////////////////
	/// TEXTURE SELECTOR
	//////////////////////////////////////////////////////////////////


	class TextureSelector : public UIObject {
	private:
		//gui::Frame frame;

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
			float x, float y, uint64_t z_index,
			float width, float height, float gridSize, 
			sf::Texture& buttonText, const sf::Texture& textureSheet);
		~TextureSelector();

		//Accessors
		const bool& getActive() const;
		const sf::IntRect& getTextureRect() const;

		void reposition(float newX, float newY);
		void resize(float width, float height);
		void recolor(sf::Color color);

		void update(const sf::Vector2f& mousePosWindow);
		void render(gui::GuiRenderer& target);
	};



	class UIBar : public UIObject
	{

	};



	class ImageBar : public UIBar
	{

	};



	class UISwitch : public ImageButton
	{

	};



	class UISlider : public UIObject
	{

	};

	

	class GenericUIList : public UIObject
	{
	protected:
		sf::Vector2f padding, objSize;
		unsigned rows, columns;

		std::vector<std::unique_ptr<gui::UIObject>> objects;

		virtual void setupDefaultColors()
		{
			this->colors["TEXT_COLOR"] = sf::Color::White;
		}
	public:
		GenericUIList(
			float x, float y, uint64_t z_index,
			float width, float height,
			float padding_x, float padding_y,
			float objWidth, float objHeight
		);
		~GenericUIList();

		/*GenericUIList(
			float x, float y, uint64_t z_index,
			float width, float height,
			float objWidth, float objHeight
		);*/

		void reposition(float newX, float newY);
		void resize(float width, float height);
		void recolor(sf::Color color);

		void update(const sf::Vector2f& mousePosWindow);
		void render(gui::GuiRenderer& target);
	};



	class TextList : public UIObject
	{
	protected:
		sf::Vector2f padding, objSize;
		unsigned rows, columns;

		std::vector<std::shared_ptr<gui::TextFrame>> texts;

		virtual void setupDefaultColors()
		{
			this->colors["TEXT_COLOR"] = sf::Color::White;
		}
	public:
		TextList(
			float x, float y, uint64_t z_index,
			float width, float height,
			float padding_x, float padding_y,
			float objWidth, float objHeight
		);
		~TextList();

		void addTextFrame(unsigned charSize, sf::Font& font, std::string text, const float tileWidth,
			tex::TextureAtlas& atlas);

		void reposition(float newX, float newY);
		void resize(float width, float height);
		void recolor(sf::Color color);

		void update(const sf::Vector2f& mousePosWindow);
		void render(gui::GuiRenderer& target);
	};



	class ButtonList : public UIObject
	{
	protected:
		sf::Vector2f padding;
		std::vector<std::shared_ptr<gui::Button>> buttons;

		virtual void setupDefaultColors()
		{
			this->colors["TEXT_COLOR"] = sf::Color::White;
		}
	public:
		ButtonList(
			float x, float y, uint64_t z_index,
			float width, float height,
			float padding_x, float padding_y
		) {};
		~ButtonList() {}

		//void addButton()

		std::shared_ptr<gui::Button> returnButton();

		void reposition(float newX, float newY) {}
		void resize(float width, float height) {}
		void recolor(sf::Color color) {}

		void update(const sf::Vector2f& mousePosWindow) {}
		void render(gui::GuiRenderer& target) {}
	};
};


