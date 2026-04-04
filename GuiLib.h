#pragma once

namespace gui2 {
	enum BUTTON_STATES {
		BTN_IDLE = 0,
		BTN_HOVER,
		BTN_ACTIVE
	};

	enum UI_ALIGNMENT
	{
		LEFT_ALIGNMENT,
		RIGHT_ALIGNMENT,
		CENTER_ALIGNMENT,
		JUSTIFY_ALIGNMENT,

		TOP_ALIGNMENT,
		BOTTOM_ALIGNMENT,
	};

	enum IMG_PROPERTY {
		FIXED_SIZE,
		SCALE_TO_FIT,
		REPEAT
	};

	struct TEXT_LINE 
	{
		std::string text = "";
		sf::Vector2i position = sf::Vector2i(0, 0);

		TEXT_LINE(const std::string& text, const sf::Vector2i& pos) 
		{
			this->text = text;
			this->position = pos;
		}
	};

	struct gui_uuid {
		uint32_t self_id = 0;
		uint32_t z_index = 0;
	};

	struct cmp
	{
		bool operator()(gui2::gui_uuid a, gui2::gui_uuid b) const { return a.z_index < b.z_index; }
	};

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
		std::function<void()> onHoverStart;
		std::function<void()> onHoverEnd;
	};

	class Widget {
		friend class GuiLib;
	protected:
		typedef std::function<void(Widget&, float, float)> func_modifier;

		sf::RectangleShape shape;

		sf::Vector2f position{}, size{};

		Delegate eventCallbacks;

		std::unordered_map<std::string, func_modifier> function_map;
		std::unordered_map<std::string, sf::Color> colors;

		std::pair<gui2::gui_uuid, std::weak_ptr<gui2::Widget>> owner_widget;
		std::multimap<gui2::gui_uuid, std::weak_ptr<gui2::Widget>, cmp> child_widgets;

		bool toDestroy = false;
		//std::string name;

		void mapFunctionToString()
		{
			this->function_map["Reposition"] = &Widget::reposition;
			this->function_map["Resize"] = &Widget::resize;
		}

		virtual void setupDefaultColors() {};
		virtual void calculateFromTween()
		{
			if (!this->tweenComp.isPlaying())
				return;

			auto vals = this->tweenComp.getCurrentValues();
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
			this->tweenComp.playQueue(0.f);
			this->calculateFromTween();
		};
		virtual void removeChild(gui2::gui_uuid child_id) {
			for (auto render_itr = this->child_widgets.begin(); render_itr != this->child_widgets.end();)
			{
				if (render_itr->first.self_id == child_id.self_id)
				{
					render_itr = this->child_widgets.erase(render_itr);
					break;
				}
				else
				{
					++render_itr;
				}
			}
		};

	public:
		bool disabled = false;
		twn::TweenComp tweenComp;

		sf::Vector2f getPosition() const
		{
			return this->position;
		}
		sf::Vector2f getSize() const
		{
			return this->size;
		}
		bool isWithinBounds(sf::Vector2f pos)
		{
			return this->shape.getGlobalBounds().contains(pos);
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
		virtual void addChild(gui2::gui_uuid child_uuid, std::shared_ptr<gui2::Widget> child_widget) {
			this->child_widgets.insert({ child_uuid, child_widget });
		}
		virtual void addOwner(gui2::gui_uuid owner_uuid, std::shared_ptr<gui2::Widget> owner_widget)
		{
			if (!this->owner_widget.first.self_id == 0)
				this->owner_widget.second.reset();

			this->owner_widget = { owner_uuid, owner_widget };
		}
		virtual void removeOwner()
		{
			this->owner_widget.second.reset();
			this->owner_widget.first = { 0, 0 };
		}

		virtual void reposition(float xPos, float yPos)
		{
			if (!this->child_widgets.empty())
			{
				for (auto child_itr = this->child_widgets.begin();
					child_itr != this->child_widgets.end(); ++child_itr)
				{
					if (!child_itr->second.expired())
					{
						auto ptr = child_itr->second.lock();
						sf::Vector2f offset = ptr->getPosition() - this->position;
						ptr->reposition(xPos + offset.x, yPos + offset.y);
					}
				}
			}

			this->shape.setPosition({ xPos, yPos });
			this->position = { xPos, yPos };
		}
		virtual void resize(float width, float height)
		{
			this->shape.setSize({ width, height });
			this->size = { width, height };
		}
		virtual void recolor(sf::Color color)
		{
			this->shape.setFillColor(color);
		}

		void updateFromTween(std::string prop, float a, float b, float c, float d)
		{
			if (prop == "Reposition")
			{
				this->function_map["Reposition"](*this, a, b);
			}
			else if (prop == "Resize")
			{
				this->function_map["Resize"](*this, a, b);
			}
			else if (prop == "Recolor")
			{
				this->recolor({ (uint8_t)a, (uint8_t)b, (uint8_t)c, (uint8_t)d });
			}
		};

		virtual void update(const sf::Vector2f& mousePos)
		{
			this->updateTween();

			for (auto child = this->child_widgets.begin(); child != this->child_widgets.end(); )
			{
				if (!child->second.expired() && !child->second.lock()->disabled)
				{
					child->second.lock()->update(mousePos);
					++child;
				}
				else
				{
					child = this->child_widgets.erase(child);
				}
			}
		}
		virtual void render(sf::RenderTarget& target)
		{
			for (auto& child : this->child_widgets)
			{
				if (!child.second.expired() && child.second.lock()->disabled != true)
				{
					child.second.lock()->render(target);
				}
			}
		};

		virtual void cleanupChildWidgets()
		{
			for (auto iter = this->child_widgets.begin(); iter != this->child_widgets.end(); )
			{
				if (iter->second.expired() || iter->first.self_id == 0)
				{
					iter = this->child_widgets.erase(iter);
				}
				else {
					++iter;
				}
			}
		}
		virtual void destroy()
		{
			for (auto child = this->child_widgets.begin(); child != this->child_widgets.end(); ++child)
			{
				if (!child->second.expired())
				{
					child->second.lock()->destroy();
				}
			}

			this->child_widgets.clear();
			this->toDestroy = true;
		};
	};

	class FolderWidget : public Widget
	{

	};

	class FrameWidget : public Widget
	{
		friend class GuiLib;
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
		FrameWidget(
			float x, float y,
			float width, float height,
			const float tileWidth,
			tex::TextureAtlas& atlas);

		virtual ~FrameWidget();

		sf::FloatRect getExtent();

		void reposition(float newX, float newY);
		void resize(float newWidth, float newHeight);
		void recolor(sf::Color color);

		void update(const sf::Vector2f& mousePos);
		void render(sf::RenderTarget& target);
	};

	class TextLabelWidget : public Widget
	{
		friend class GuiLib;
	protected:
		std::vector<gui2::TEXT_LINE> text_parts;
		std::string baseString;
		sf::Font& font;
		unsigned charSize;
		gui2::UI_ALIGNMENT alignmentX;
		gui2::UI_ALIGNMENT alignmentY;
		sf::Text text;

		virtual void setupDefaultColors()
		{
			this->colors["TEXT_COLOR"] = sf::Color::White;
		}

		void recalculateText();
	public:
		TextLabelWidget(
			float x, float y,
			float width, float height,
			unsigned charSize, sf::Font& font,
			std::string text);
		virtual ~TextLabelWidget();

		[[nodiscard]] sf::Text returnText() const {
			return this->text;
		}

		void setAlignment(gui2::UI_ALIGNMENT alignmentX, gui2::UI_ALIGNMENT alignmentY = TOP_ALIGNMENT)
		{
			this->alignmentX = alignmentX;
			this->alignmentY = alignmentY;
			this->recalculateText();
		}
		void setString(const std::string& text)
		{
			this->baseString = text;
			this->recalculateText();
		}
		void reposition(float newX, float newY);
		void resize(float newWidth, float newHeight);
		void recolor(sf::Color color);
		void setTextColor(std::string targetColor, sf::Color color);

		void update(const sf::Vector2f& mousePos);
		void render(sf::RenderTarget& target);
	};

	class ImageLabelWidget : public Widget 
	{
		friend class GuiLib;
	protected:
		sf::Texture& imageTexture;
		gui2::IMG_PROPERTY imageSizeProp;

		virtual void setupDefaultColors()
		{
			colors["IMAGE_COLOR"] = sf::Color::White;
		}
	public:
		ImageLabelWidget(
			float x, float y,
			float width, float height,
			sf::Texture& image,
			sf::Color imageColor,
			gui2::IMG_PROPERTY sizeProp
		);

		virtual ~ImageLabelWidget();

		void reposition(float newX, float newY);
		void resize(float newWidth, float newHeight);
		void recolor(sf::Color color);

		void update(const sf::Vector2f& mousePos);
		void render(sf::RenderTarget& target);
	};

	class ButtonWidget : public Widget {
		friend class GuiLib;
	protected:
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
		short unsigned buttonState;

		ButtonWidget(
			float x, float y,
			float width, float height);
		virtual ~ButtonWidget() {};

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
		void subscribeToHoverStartEvent(std::function<void()> onHoverStart)
		{
			this->eventCallbacks.onHoverStart = onHoverStart;
		}
		void subscribeToHoverEndEvent(std::function<void()> onHoverEnd)
		{
			this->eventCallbacks.onHoverEnd = onHoverEnd;
		}

		void onPress();
		void onRelease();
		void onHoverStart();
		void onHoverEnd();

		virtual void update(const sf::Vector2f& mousePos);
		virtual void render(sf::RenderTarget& target);
	};

	class ListWidget : public Widget
	{
		friend class GuiLib;
	protected:
		sf::Vector2f padding, objSize;
		unsigned rows, columns;

		virtual void setupDefaultColors()
		{
			this->colors["TEXT_COLOR"] = sf::Color::White;
		}
		void removeChild(gui2::gui_uuid child_id);
	public:
		ListWidget(
			float x, float y,
			float width, float height,
			float padding_x, float padding_y,
			float objWidth, float objHeight);
		virtual ~ListWidget();

		/*GenericUIList(
			float x, float y, uint64_t z_index,
			float width, float height,
			float objWidth, float objHeight
		);*/

		void recalculate();

		void addChild(gui2::gui_uuid child_uuid, std::shared_ptr<gui2::Widget> child_widget);

		void reposition(float newX, float newY);
		void resize(float width, float height);
		void recolor(sf::Color color);

		void update(const sf::Vector2f& mousePosWindow);
		void render(sf::RenderTarget& target);
	};

	class ScrollingFrameWidget : public Widget
	{

	};

	class DropDownWidget : public Widget
	{

	};

	class TextBoxWidget : public Widget
	{

	};

	class BarWidget : public Widget
	{

	};

	class WindowWidget : public FrameWidget, public TextLabelWidget, public ButtonWidget
	{

	};

	class ImageButton : public ImageLabelWidget, public ButtonWidget
	{

	};

	typedef std::map<std::string, std::pair<gui2::gui_uuid, std::shared_ptr<gui2::ButtonWidget>>>::reverse_iterator rev_btn_itr;
	typedef std::multimap<gui2::gui_uuid, std::weak_ptr<gui2::Widget>, cmp>::reverse_iterator rev_hierarchy_wid_itr;

	// 
	class GuiLib
	{
	private:
		static std::multimap<gui2::gui_uuid, std::shared_ptr<gui2::Widget>, cmp> widgets;

		template <typename T>
		static void destroyMarkedWidgets(std::map<std::string, std::pair<gui2::gui_uuid, std::shared_ptr<T>>>& container)
		{
			for (auto itr = container.begin(); itr != container.end();)
			{
				if (itr->second.second->toDestroy == true)
				{
					itr->second.second.reset();
					itr = container.erase(itr);
				}
				else {
					++itr;
				}
			}
		};

		static gui2::gui_uuid findHighestButton(sf::Vector2f mousePos, std::shared_ptr<gui2::Widget> child_to_search)
		{
			rev_hierarchy_wid_itr child_itr;

			for (child_itr = child_to_search->child_widgets.rbegin(); child_itr != child_to_search->child_widgets.rend(); ++child_itr)
			{
				auto shrd_ptr = child_itr->second.lock();
				if (!shrd_ptr) { continue; }

				if (!shrd_ptr->disabled)
				{
					if (shrd_ptr->child_widgets.empty() && typeid(*shrd_ptr.get()) == typeid(gui2::ButtonWidget) && shrd_ptr->isWithinBounds(mousePos))
					{
						return child_itr->first;
					}
					else
					{
						auto val = GuiLib::findHighestButton(mousePos, shrd_ptr);

						if (val.self_id == 0)
							continue;
						else
							return val;
					}
				}
			}

			return {};
		};

	public:
		static std::map<std::string, std::pair<gui2::gui_uuid, std::shared_ptr<gui2::FrameWidget>>> frame_widgets;
		static std::map<std::string, std::pair<gui2::gui_uuid, std::shared_ptr<gui2::TextLabelWidget>>> text_label_widgets;
		static std::map<std::string, std::pair<gui2::gui_uuid, std::shared_ptr<gui2::ImageLabelWidget>>> image_label_widgets;
		static std::map<std::string, std::pair<gui2::gui_uuid, std::shared_ptr<gui2::ListWidget>>> list_widgets;
		static std::map<std::string, std::pair<gui2::gui_uuid, std::shared_ptr<gui2::ButtonWidget>>> button_widgets;

		static std::pair<gui2::gui_uuid, std::shared_ptr<gui2::Widget>> renderHead;

		static void createFrame(
			std::string frameName,
			sf::Vector2f pos, uint32_t z_index,
			sf::Vector2f size,
			const float tileWidth,
			tex::TextureAtlas& atlas);

		static void createTextLabel(
			std::string labelName,
			sf::Vector2f pos, uint32_t z_index,
			sf::Vector2f size,
			unsigned charSize, sf::Font& font,
			std::string text);

		static void createButton(
			std::string buttonName,
			sf::Vector2f pos, uint32_t z_index,
			sf::Vector2f size);

		static void createList(
			std::string listName,
			sf::Vector2f pos, uint32_t z_index,
			sf::Vector2f size,
			float padding_x, float padding_y,
			float objWidth, float objHeight);

		static void createImageLabel(
			std::string labelName,
			sf::Vector2f pos, uint32_t z_index,
			sf::Vector2f size,
			sf::Texture& image,
			gui2::IMG_PROPERTY sizeProp = gui2::FIXED_SIZE,
			sf::Color color = sf::Color::White);

		static void makeOwnership(gui2::gui_uuid owner_id, gui2::gui_uuid child_id);
		static void destroyWidget(gui2::gui_uuid widget_id);

		static void printHierarchy(int tab_spaces, std::shared_ptr<gui2::Widget> child_to_search)
		{
			for (int i = 0; i < tab_spaces; i++)
			{
				std::cout << "\t";
			}

			auto id_name = typeid(*child_to_search.get()).name();

			std::cout << id_name << "\n";

			rev_hierarchy_wid_itr child_itr;

			for (child_itr = child_to_search->child_widgets.rbegin(); child_itr != child_to_search->child_widgets.rend(); ++child_itr)
			{
				auto shrd_ptr = child_itr->second.lock();
				if (!shrd_ptr) { continue; }

				auto child_id = typeid(*shrd_ptr.get()).name();

				GuiLib::printHierarchy(tab_spaces + 1, shrd_ptr);
			}
		};

		static void update(const sf::Vector2f& mousePos);
		static void render(sf::RenderTarget& target);
	};
}

