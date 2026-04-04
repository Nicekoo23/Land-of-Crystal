#include "stdafx.h"
#include "GuiLib.h"


//////////////////////////////////////////////////////////////////////////////////////////////////////////
// FRAME
//////////////////////////////////////////////////////////////////////////////////////////////////////////

gui2::FrameWidget::FrameWidget(
	float x, float y,
	float width, float height,
	const float tileWidth,
	tex::TextureAtlas& atlas
) :
	frameBottom(atlas.getSubImage({ 1,2 })), frameBottomLeft(atlas.getSubImage({ 0,2 })), frameBottomRight(atlas.getSubImage({ 2,2 })),
	frameCenter(atlas.getSubImage({ 1,1 })), frameCenterLeft(atlas.getSubImage({ 0,1 })), frameCenterRight(atlas.getSubImage({ 2,1 })),
	frameTop(atlas.getSubImage({ 1,0 })), frameTopLeft(atlas.getSubImage({ 0,0 })), frameTopRight(atlas.getSubImage({ 2,0 }))
{
	//this->local_id = id;
	
	this->tileWidth = tileWidth;

	this->position = { x, y };
	this->size = { width, height };

	this->shape.setPosition({ x, y });
	this->shape.setSize({ width, height });

	frameTopLeft.setPosition({ x, y });
	frameTopRight.setPosition({ x + width - tileWidth, y });
	frameBottomLeft.setPosition({ x, y + height - tileWidth });
	frameBottomRight.setPosition({ x + width - tileWidth, y + height - tileWidth });

	frameCenter.setPosition({ x + tileWidth, y + tileWidth });
	frameCenter.setScale(
		{
			(width - (tileWidth * 2)) / tileWidth,
			(height - (tileWidth * 2)) / tileWidth
		}
	);

	frameTop.setPosition({ x + tileWidth, y });
	frameTop.setScale(
		{
			(width - (tileWidth * 2)) / tileWidth,
			1
		}
	);

	frameBottom.setPosition({ x + tileWidth, y + height - tileWidth });
	frameBottom.setScale(
		{
			(width - (tileWidth * 2)) / tileWidth,
			1
		}
	);

	frameCenterLeft.setPosition({ x, y + tileWidth });
	frameCenterLeft.setScale(
		{
			1,
			(height - (tileWidth * 2)) / tileWidth
		}
	);

	frameCenterRight.setPosition({ x + width - tileWidth, y + tileWidth });
	frameCenterRight.setScale(
		{
			1,
			(height - (tileWidth * 2)) / tileWidth
		}
	);

	//this->fabricateId();
	this->mapFunctionToString();

	//this->name = name;
}

gui2::FrameWidget::~FrameWidget()
{

}

sf::FloatRect gui2::FrameWidget::getExtent()
{
	return sf::FloatRect(this->position, this->size);
}

void gui2::FrameWidget::reposition(float newX, float newY)
{
	gui2::Widget::reposition(newX, newY);

	frameTopLeft.setPosition({ newX, newY });
	frameTopRight.setPosition({ newX + size.x - tileWidth, newY });
	frameBottomLeft.setPosition({ newX, newY + size.y - tileWidth });
	frameBottomRight.setPosition({ newX + size.x - tileWidth, newY + size.y - tileWidth });
	frameCenter.setPosition({ newX + tileWidth, newY + tileWidth });
	frameTop.setPosition({ newX + tileWidth, newY });
	frameBottom.setPosition({ newX + tileWidth, newY + size.y - tileWidth });
	frameCenterLeft.setPosition({ newX, newY + tileWidth });
	frameCenterRight.setPosition({ newX + size.x - tileWidth, newY + tileWidth });
}

void gui2::FrameWidget::resize(float newWidth, float newHeight)
{
	this->size = { newWidth, newHeight };
	this->shape.setSize({ newWidth, newHeight });

	frameCenter.setScale(
		{
			(newWidth - (tileWidth * 2)) / tileWidth,
			(newHeight - (tileWidth * 2)) / tileWidth
		}
	);

	frameTop.setScale(
		{
			(newWidth - (tileWidth * 2)) / tileWidth,
			1
		}
	);

	frameBottom.setScale(
		{
			(newWidth - (tileWidth * 2)) / tileWidth,
			1
		}
	);

	frameCenterLeft.setScale(
		{
			1,
			(newHeight - (tileWidth * 2)) / tileWidth
		}
	);

	frameCenterRight.setScale(
		{
			1,
			(newHeight - (tileWidth * 2)) / tileWidth
		}
	);

	this->reposition(this->position.x, this->position.y);
}

void gui2::FrameWidget::recolor(sf::Color color)
{
	frameBottom.setColor(color);
	frameBottomLeft.setColor(color);
	frameBottomRight.setColor(color);
	frameCenter.setColor(color);
	frameCenterLeft.setColor(color);
	frameCenterRight.setColor(color);
	frameTop.setColor(color);
	frameTopLeft.setColor(color);
	frameTopRight.setColor(color);
}

void gui2::FrameWidget::update(const sf::Vector2f& mousePos)
{
	gui2::Widget::update(mousePos);
}

void gui2::FrameWidget::render(sf::RenderTarget& target)
{
	if (this->disabled != true)
	{
		if (this->eventCallbacks.onRender)
			this->eventCallbacks.onRender();

		target.draw(frameTopLeft);
		target.draw(frameTopRight);
		target.draw(frameBottomLeft);
		target.draw(frameBottomRight);
		target.draw(frameCenter);
		target.draw(frameTopLeft);
		target.draw(frameTop);
		target.draw(frameBottom);
		target.draw(frameCenterLeft);
		target.draw(frameCenterRight);

		gui2::Widget::render(target);
	}
}




void gui2::TextLabelWidget::recalculateText()
{
	//std::cout << "SIZE X " << this->size.x << "\n";

	this->text_parts.clear();

	std::stringstream str_ss(this->baseString);
	std::string t_str;
	std::string constructed_str = "";

	char dlim = ' ';

	float extentY = 0.f;
	float extentX = 0.f;

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// LINE CREATOR & X AXIS ALIGNMENT LAMBDA FUNC

	auto lineCreator = [&]() 
		{
			this->text.setString(constructed_str);
			int boundX = this->text.getLocalBounds().size.x;

			int paddingX = 0;

			if (this->alignmentX == gui2::UI_ALIGNMENT::RIGHT_ALIGNMENT) 
				paddingX = this->size.x - boundX;
			else if (this->alignmentX == gui2::UI_ALIGNMENT::CENTER_ALIGNMENT)
				paddingX = (this->size.x - boundX) / 2;

			this->text_parts.emplace_back(gui2::TEXT_LINE( constructed_str, {(int)this->position.x + paddingX, (int)this->position.y + static_cast<int>(extentY)} ));

			//std::cout << "----" << constructed_str << "----\n";
		};

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// TEXT TRUNCATION & WRAPPING

	while (std::getline(str_ss, t_str, dlim))
	{
		float wordExtentY = 0.f;
		float wordExtentX = 0.f;

		for (auto& ltr_itr : t_str)
		{
			sf::Glyph ltr_gly = this->font.getGlyph(ltr_itr, this->charSize, false);
			wordExtentX += ltr_gly.advance;
			wordExtentY = std::max(wordExtentY, ltr_gly.bounds.size.y);
		}

		if (constructed_str != "")
			wordExtentX += this->font.getGlyph(' ', this->charSize, false).advance;

		if (extentX + wordExtentX >= this->size.x)
		{
			lineCreator();
			extentY += charSize + charSize - wordExtentY;
			constructed_str = "";
			extentX = 0.f;
		}

		if (constructed_str != "")
			constructed_str = constructed_str + " " + t_str;
		else
			constructed_str = constructed_str + t_str;

		extentX += wordExtentX;
	}

	if (constructed_str != "")
		lineCreator();

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Y AXIS ALIGNMENT

	float paddingY = 0.f;

	if (this->alignmentY == gui2::UI_ALIGNMENT::BOTTOM_ALIGNMENT)
		paddingY = this->size.y - extentY;
	else if (this->alignmentY == gui2::UI_ALIGNMENT::CENTER_ALIGNMENT)
		paddingY = (this->size.y - extentY) / 2.f;

#ifdef UI_DEBUG_TEXT_LABEL_Y_ALIGNMENT
	std::cout << "SIZE Y " << this->size.y << "\n";
	std::cout << "EXTENT Y " << extentY << "\n";
	std::cout << "ALIGNMENT Y " << paddingY << "\n";
#endif

	for (auto& text_line : this->text_parts)
	{
		text_line.position = text_line.position + sf::Vector2i(0, paddingY);
	}

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
}


gui2::TextLabelWidget::TextLabelWidget(
	float x, float y,
	float width, float height, unsigned charSize, sf::Font& font, std::string text
	): font(font), text(font, text, charSize), alignmentX(LEFT_ALIGNMENT)
{
	
	this->position = { x,y };
	this->size = { width, height };
	this->charSize = charSize;
	this->baseString = text;

	this->text.setPosition(this->position);
	this->mapFunctionToString();
	this->recalculateText();
}

gui2::TextLabelWidget::~TextLabelWidget()
{
}

void gui2::TextLabelWidget::reposition(float newX, float newY)
{
	for (auto& text_line : this->text_parts)
	{
		sf::Vector2i offset = text_line.position - sf::Vector2i((int)this->position.x, (int)this->position.y);
		text_line.position = sf::Vector2i(newX, newY) + offset;
	}

	gui2::Widget::reposition(newX, newY);

	// this->text.setPosition(this->position);
}

void gui2::TextLabelWidget::resize(float newWidth, float newHeight)
{
	//auto size = text.getS();
	//std::cout << "SCALE X : " << scale.x << "\nSCALE Y : " << scale.y << "\n";
	gui2::Widget::resize(newWidth, newHeight);
	this->recalculateText();
}

void gui2::TextLabelWidget::recolor(sf::Color color)
{
	this->text.setFillColor(color);
}

void gui2::TextLabelWidget::setTextColor(std::string targetColor, sf::Color color)
{
	this->colors[targetColor] = color;
	this->recolor(color);
}

void gui2::TextLabelWidget::update(const sf::Vector2f& mousePos)
{
	gui2::Widget::update(mousePos);
}

void gui2::TextLabelWidget::render(sf::RenderTarget& target)
{
	if (this->disabled != true)
	{
		if (this->eventCallbacks.onRender)
			this->eventCallbacks.onRender();

		//std::cout << "TEXT RENDERING\n";
		for (auto& texts : this->text_parts)
		{
			this->text.setPosition(sf::Vector2f(texts.position.x, texts.position.y));
			this->text.setString(texts.text);
			target.draw(this->text);
		}

		gui2::Widget::render(target);
	}
}




gui2::ImageLabelWidget::ImageLabelWidget(
	float x, float y,
	float width, float height,
	sf::Texture& image,
	sf::Color imageColor,
	gui2::IMG_PROPERTY sizeProp
) : imageTexture(image)
{
	this->position = { x, y };
	this->size = { width, height };

	this->setupDefaultColors();

	this->shape.setPosition(sf::Vector2f(x, y));
	this->shape.setSize(sf::Vector2f(width, height));

	this->shape.setTexture(&image);

	this->mapFunctionToString();
	this->colors["IMAGE_COLOR"] = imageColor;
}

gui2::ImageLabelWidget::~ImageLabelWidget()
{

}

void gui2::ImageLabelWidget::reposition(float newX, float newY)
{
	gui2::Widget::reposition(newX, newY);
}

void gui2::ImageLabelWidget::resize(float newWidth, float newHeight)
{
	gui2::Widget::resize(newWidth, newHeight);
}

void gui2::ImageLabelWidget::recolor(sf::Color color)
{
	this->colors["IMAGE_COLOR"] = color;
	gui2::Widget::recolor(color);
}

void gui2::ImageLabelWidget::update(const sf::Vector2f& mousePos)
{
	gui2::Widget::update(mousePos);
}

void gui2::ImageLabelWidget::render(sf::RenderTarget& target)
{
	target.draw(this->shape);
	gui2::Widget::render(target);

	if (this->eventCallbacks.onRender)
		this->eventCallbacks.onRender();
}





gui2::ButtonWidget::ButtonWidget(
	float x, float y,
	float width, float height)
{
	//this->local_id = id;
	this->buttonState = BTN_IDLE;

	this->position = { x, y };
	this->size = { width, height };

	this->setupDefaultColors();

	this->shape.setPosition(sf::Vector2f(x, y));
	this->shape.setSize(sf::Vector2f(width, height));
	this->shape.setFillColor(this->colors["IDLE_COLOR"]);
	this->shape.setOutlineThickness(1.f);
	this->shape.setOutlineColor(this->colors["OUTLINE_IDLE_COLOR"]);

	this->mapFunctionToString();
}

void gui2::ButtonWidget::onPress()
{
	this->buttonState = gui2::BTN_ACTIVE;
	if (this->eventCallbacks.onPress)
		this->eventCallbacks.onPress();
}

void gui2::ButtonWidget::onRelease()
{
	this->buttonState = gui2::BTN_IDLE;
}

void gui2::ButtonWidget::onHoverStart()
{
	this->buttonState = gui2::BTN_HOVER;
	if (this->eventCallbacks.onHoverStart)
		this->eventCallbacks.onHoverStart();
}

void gui2::ButtonWidget::onHoverEnd()
{
	this->buttonState = gui2::BTN_IDLE;
	if (this->eventCallbacks.onHoverEnd)
		this->eventCallbacks.onHoverEnd();
}

void gui2::ButtonWidget::update(const sf::Vector2f& mousePos)
{
	gui2::Widget::update(mousePos);
}

void gui2::ButtonWidget::render(sf::RenderTarget& target)
{
	gui2::Widget::render(target);

	if (this->eventCallbacks.onRender)
		this->eventCallbacks.onRender();
}





gui2::ListWidget::ListWidget(
	float x, float y,
	float width, float height,
	float padding_x, float padding_y,
	float objWidth, float objHeight)
{
	
	this->position = { x, y };
	this->size = { width, height };
	this->padding = { padding_x, padding_y };
	this->objSize = { objWidth, objHeight };

	rows = static_cast<unsigned>((width - padding_x) / (objWidth + padding_x));
	columns = static_cast<unsigned>((height - padding_y) / (objHeight + padding_y));

	this->shape.setPosition({ x,y });
	this->shape.setSize({ width, height });

	this->mapFunctionToString();
}

gui2::ListWidget::~ListWidget()
{
	child_widgets.clear();
}

void gui2::ListWidget::recalculate()
{
	int i = 0;

	for (auto& child : this->child_widgets)
	{
		int num_cols = i / rows;
		int num_rows = i - rows * num_cols;

		sf::Vector2f pos = {
			position.x + padding.x + (objSize.x + padding.x) * num_rows,
			position.y + padding.y + (objSize.y + padding.y) * num_cols
		};

		child.second.lock()->reposition(pos.x, pos.y);

		++i;
	}
}

void gui2::ListWidget::addChild(
	gui2::gui_uuid child_uuid, std::shared_ptr<gui2::Widget> child_widget)
{
	child_widget->resize(objSize.x, objSize.y);
	this->child_widgets.insert({ child_uuid, child_widget });

	this->recalculate();
}

/*gui::GenericUIList::GenericUIList(
	float x, float y, uint64_t z_index,
	float width, float height,
	float objWidth, float objHeight)
{
	this->position = { x, y };
	this->size = { width, height };
	this->padding = { padding_x, padding_y };
	this->z_index = z_index;
}*/

void gui2::ListWidget::reposition(float newX, float newY)
{
	gui2::Widget::reposition(newX, newY);
}

void gui2::ListWidget::resize(float width, float height)
{
}

void gui2::ListWidget::recolor(sf::Color color)
{
}

void gui2::ListWidget::update(const sf::Vector2f& mousePosWindow)
{
	gui2::Widget::update(mousePosWindow);
}

void gui2::ListWidget::render(sf::RenderTarget& target)
{
	if (this->disabled != true)
	{
		if (this->eventCallbacks.onRender)
			this->eventCallbacks.onRender();

		gui2::Widget::render(target);
		//if (!disabled)
			//for (auto& itr : child_widgets)
				//itr.second->render(target);
	}
}

void gui2::ListWidget::removeChild(gui2::gui_uuid child_id)
{
	gui2::Widget::removeChild(child_id);
	this->recalculate();
}









std::multimap<gui2::gui_uuid, std::shared_ptr<gui2::Widget>, gui2::cmp> gui2::GuiLib::widgets;

std::map<std::string, std::pair<gui2::gui_uuid, std::shared_ptr<gui2::FrameWidget>>> gui2::GuiLib::frame_widgets;
std::map<std::string, std::pair<gui2::gui_uuid, std::shared_ptr<gui2::TextLabelWidget>>> gui2::GuiLib::text_label_widgets;
std::map<std::string, std::pair<gui2::gui_uuid, std::shared_ptr<gui2::ImageLabelWidget>>> gui2::GuiLib::image_label_widgets;
std::map<std::string, std::pair<gui2::gui_uuid, std::shared_ptr<gui2::ListWidget>>> gui2::GuiLib::list_widgets;
std::map<std::string, std::pair<gui2::gui_uuid, std::shared_ptr<gui2::ButtonWidget>>> gui2::GuiLib::button_widgets;

gui2::gui_uuid newUUID = {
		Randomizer::getRandomNumber(),
		0
};

std::pair<gui2::gui_uuid, std::shared_ptr<gui2::Widget>> gui2::GuiLib::renderHead = { newUUID, std::make_shared<gui2::Widget>(gui2::Widget()) };


void gui2::GuiLib::createFrame(
	std::string frameName, 
	sf::Vector2f pos, uint32_t z_index,
	sf::Vector2f size, 
	const float tileWidth, tex::TextureAtlas& atlas)
{
	gui2::gui_uuid newUUID = {
		Randomizer::getRandomNumber(),
		z_index
	};

	auto newFrame = std::make_shared<gui2::FrameWidget>(
		gui2::FrameWidget(
			pos.x, pos.y, 
			size.x, size.y,
			tileWidth, atlas
		)
	);

	GuiLib::renderHead.second->addChild(newUUID, newFrame);
	newFrame->addOwner(GuiLib::renderHead.first, GuiLib::renderHead.second);

	GuiLib::frame_widgets[frameName] = std::make_pair(newUUID, newFrame);
	GuiLib::widgets.insert({ newUUID, newFrame });
}

void gui2::GuiLib::createTextLabel(
	std::string frameName,
	sf::Vector2f pos, uint32_t z_index,
	sf::Vector2f size,
	unsigned charSize, sf::Font& font,
	std::string text)
{
	gui2::gui_uuid newUUID = {
		Randomizer::getRandomNumber(),
		z_index
	};

	auto newTextLabel = std::make_shared<gui2::TextLabelWidget>(
		gui2::TextLabelWidget(
			pos.x, pos.y,
			size.x, size.y,
			charSize, font, text
		)
	);

	GuiLib::renderHead.second->addChild(newUUID, newTextLabel);
	newTextLabel->addOwner(GuiLib::renderHead.first, GuiLib::renderHead.second);

	GuiLib::text_label_widgets[frameName] = std::make_pair(newUUID, newTextLabel);
	GuiLib::widgets.insert({ newUUID, newTextLabel });
}

void gui2::GuiLib::createButton(
	std::string buttonName,
	sf::Vector2f pos, uint32_t z_index, 
	sf::Vector2f size)
{
	gui2::gui_uuid newUUID = {
		Randomizer::getRandomNumber(),
		z_index
	};

	auto newButton = std::make_shared<gui2::ButtonWidget>(
		gui2::ButtonWidget(
			pos.x, pos.y,
			size.x, size.y
		)
	);

	GuiLib::renderHead.second->addChild(newUUID, newButton);
	newButton->addOwner(GuiLib::renderHead.first, GuiLib::renderHead.second);

	GuiLib::button_widgets[buttonName] = std::make_pair(newUUID, newButton);
	GuiLib::widgets.insert({ newUUID, newButton });
}

void gui2::GuiLib::createList(
	std::string listName, 
	sf::Vector2f pos, uint32_t z_index, 
	sf::Vector2f size, 
	float padding_x, float padding_y, 
	float objWidth, float objHeight)
{
	gui2::gui_uuid newUUID = {
		Randomizer::getRandomNumber(),
		z_index
	};

	auto newList = std::make_shared<gui2::ListWidget>(
		gui2::ListWidget(
			pos.x, pos.y,
			size.x, size.y,
			padding_x, padding_y,
			objWidth, objHeight
		)
	);

	GuiLib::renderHead.second->addChild(newUUID, newList);
	newList->addOwner(GuiLib::renderHead.first, GuiLib::renderHead.second);

	GuiLib::list_widgets[listName] = std::make_pair(newUUID, newList);
	GuiLib::widgets.insert({ newUUID, newList });
}

void gui2::GuiLib::createImageLabel(
	std::string labelName, 
	sf::Vector2f pos, uint32_t z_index, 
	sf::Vector2f size, 
	sf::Texture& image, 
	gui2::IMG_PROPERTY sizeProp, sf::Color color)
{
	gui2::gui_uuid newUUID = {
		Randomizer::getRandomNumber(),
		z_index
	};

	auto newImageLabel = std::make_shared<gui2::ImageLabelWidget>(
		gui2::ImageLabelWidget(
			pos.x, pos.y,
			size.x, size.y,
			image, color,
			sizeProp
		)
	);

	GuiLib::renderHead.second->addChild(newUUID, newImageLabel);
	newImageLabel->addOwner(GuiLib::renderHead.first, GuiLib::renderHead.second);

	GuiLib::image_label_widgets[labelName] = std::make_pair(newUUID, newImageLabel);
	GuiLib::widgets.insert({ newUUID, newImageLabel });
}

void gui2::GuiLib::makeOwnership(gui2::gui_uuid owner_id, gui2::gui_uuid child_id)
{
	int counter = 0;
	std::shared_ptr<gui2::Widget> owner;
	std::shared_ptr<gui2::Widget> child;

	for (auto itr = GuiLib::widgets.begin(); itr != GuiLib::widgets.end(); ++itr)
	{
		if (counter == 2) { break; }
		if (itr->first.self_id == owner_id.self_id)
		{
			owner = itr->second;
			counter++;
		}
		else if (itr->first.self_id == child_id.self_id)
		{
			child = itr->second;
			counter++;
		}
	}

	if (owner != nullptr && child != nullptr)
	{
		auto preOwner = child->owner_widget.second;

		owner->addChild(child_id, child);
		child->addOwner(owner_id, owner);

		if (!preOwner.expired() && preOwner.lock() != nullptr && child->owner_widget.first.self_id != 0)
			preOwner.lock()->removeChild(child_id);
	}
	else
	{
		// ERROR
		std::cout << "ERROR - OWNER OR CHILD WAS NULL. OWNER_ID = " << owner_id.self_id << " ||| " << "CHILD_ID = " << child_id.self_id << "\n";
	}
}

void gui2::GuiLib::destroyWidget(gui2::gui_uuid widget_id)
{
	// loop through multimap to find the widget
	for (auto itr = GuiLib::widgets.begin(); itr != GuiLib::widgets.end();)
	{
		// check if widget_id matches id of the entry
		if (itr->first.self_id == widget_id.self_id)
		{
			// reset and erase the entry from this multimap
			std::cout << itr->first.self_id << "\n";
			itr->second->destroy();
			itr->second.reset();
			itr = GuiLib::widgets.erase(itr);

			// break the loop as we have found our widget and successfully removed it
			break;
		}
		else 
		{
			// increment iterator if entry does not match id
			++itr;
		}
	}

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// clean all widgets marked for destruction

	for (auto itr = GuiLib::widgets.begin(); itr != GuiLib::widgets.end();)
	{
		if (itr->second->toDestroy == true)
		{
			itr->second.reset();
			itr = GuiLib::widgets.erase(itr);
		}
		else {
			++itr;
		}
	}

	// check through every container in widget container to find entries marked for deletion, and delete them.

	// button widgets
	destroyMarkedWidgets<gui2::ButtonWidget>(GuiLib::button_widgets);

	// frame widgets
	destroyMarkedWidgets<gui2::FrameWidget>(GuiLib::frame_widgets);

	// text label widgets
	destroyMarkedWidgets<gui2::TextLabelWidget>(GuiLib::text_label_widgets);

	// image label widgets
	destroyMarkedWidgets<gui2::ImageLabelWidget>(GuiLib::image_label_widgets);

	// list widgets
	destroyMarkedWidgets<gui2::ListWidget>(GuiLib::list_widgets);

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
}

void gui2::GuiLib::update(const sf::Vector2f& mousePos)
{
	auto btnResult = InputManager::returnMouseButtonAction(sf::Mouse::Button::Left);

	gui2::gui_uuid btn_id = GuiLib::findHighestButton(mousePos, GuiLib::renderHead.second);

	if (btn_id.self_id != 0)
	{
		rev_btn_itr itr;

		for (itr = GuiLib::button_widgets.rbegin(); itr != GuiLib::button_widgets.rend(); itr++)
		{
			if (itr->second.first.self_id == btn_id.self_id)
			{
				if (btnResult == INPUT_PRESSED) {
					if (itr->second.second->buttonState != BTN_ACTIVE)
						itr->second.second->onPress();
				}
				else if (btnResult == INPUT_UNUSED)
				{
					itr->second.second->onHoverStart();
				}
				break;
			}
		}
	}

	rev_btn_itr itr;

	for (itr = GuiLib::button_widgets.rbegin(); itr != GuiLib::button_widgets.rend(); itr++)
	{
		if (btnResult == INPUT_RELEASED)
		{
			if (itr->second.second->buttonState == BTN_ACTIVE)
			{
				itr->second.second->onRelease();
			}
		}
		else if (btnResult == INPUT_UNUSED)
		{
			if (itr->second.second->buttonState == BTN_HOVER && !itr->second.second->isWithinBounds(mousePos))
			{
				itr->second.second->onHoverEnd();
			}
		}
	}

	gui2::GuiLib::renderHead.second->update(mousePos);
}

void gui2::GuiLib::render(sf::RenderTarget& target)
{
	GuiLib::renderHead.second->render(target);
}


