#include "stdafx.h"
#include "BattleUI.h"

void BattleUI::updateTurnDependentQueue(std::function<std::shared_ptr<BattleEntity>(std::string name)> getBattleEntity)
{
	this->turn_dependent_queue.executeQueue(getBattleEntity);
}

void BattleUI::initResources()
{
	if (!this->font.openFromFile("Fonts/VERDANA.ttf")) {
		throw("ERROR : EDITOR_STATE : COULD NOT LOAD FONT");
	}

	if (!this->textures["ATTACK_ICON"].loadFromFile("Resources/Images/Icons/attack_icon_atlas.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD ATTACK_ICON TEXTURE";

	if (!this->textures["ITEM_ICON"].loadFromFile("Resources/Images/Icons/item_icon_atlas.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD ITEM_ICON TEXTURE";

	if (!this->textures["MAGIC_ICON"].loadFromFile("Resources/Images/Icons/magic_icon_atlas.png"))
		throw "ERROR::GAME_STATE::FAILED TO LOAD MAGIC_ICON TEXTURE";
}

void BattleUI::initGui()
{
	//gui_manager = gui::GuiManager();

	guiLib.createList(
		"TestList",
		{ 100, 800 },
		3,
		{ 1600, 200 },
		10.f, 10.f,
		100.f, 100.f
	);

	guiLib.createFrame(
		"TestListBase",
		{ 100, 800 },
		2,
		{ 1600, 200 },
		8,
		*ResourceRegistry::getTextureAtlas("MENU_TILE_MAP")
	);

	guiLib.makeOwnership(
		guiLib.wid_container.frame_widgets["TestListBase"].first,
		guiLib.wid_container.list_widgets["TestList"].first
	);

	int  c = 0;

	for (auto& ability_options : this->player_abilities)
	{
		std::string plr_id = "plr_" + c;

		for (auto& option : ability_options)
		{
			std::string ability_id = plr_id + std::to_string(option.id);

			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			// OPTION

			guiLib.createFrame(
				ability_id,
				{ 0.f, 0.f },
				4,
				{ 100.f, 100.f },
				8.f,
				*ResourceRegistry::getTextureAtlas("MENU_TILE_MAP")
			);

			guiLib.createTextLabel(
				ability_id + "_option_label",
				{ 0.f, 0.f },
				5,
				{ 100.f, 100.f },
				16,
				this->font,
				option.name
			);

			guiLib.createButton(
				ability_id + "_option_button",
				{ 0.f, 0.f },
				6,
				{ 100.f, 100.f }
			);

			guiLib.wid_container.text_label_widgets[ability_id + "_option_label"].second->setAlignment(gui2::CENTER_ALIGNMENT, gui2::CENTER_ALIGNMENT);

			guiLib.makeOwnership(
				guiLib.wid_container.frame_widgets[ability_id].first,
				guiLib.wid_container.text_label_widgets[ability_id + "_option_label"].first
			);

			guiLib.makeOwnership(
				guiLib.wid_container.frame_widgets[ability_id].first,
				guiLib.wid_container.button_widgets[ability_id + "_option_button"].first
			);

			guiLib.makeOwnership(
				guiLib.wid_container.list_widgets["TestList"].first,
				guiLib.wid_container.frame_widgets[ability_id].first
			);

			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			// INFO BOX

			guiLib.createFrame(
				ability_id + "_InfoFrame",
				{ 120, 490 },
				7,
				{ 200.f, 100.f },
				8.f,
				*ResourceRegistry::getTextureAtlas("MENU_TILE_MAP")
			);

			guiLib.createTextLabel(
				ability_id + "_InfoLabel",
				{ 120, 490 },
				8,
				{ 200.f, 100.f },
				16,
				this->font,
				option.desc
			);

			guiLib.wid_container.text_label_widgets[ability_id + "_InfoLabel"].second->setAlignment(gui2::CENTER_ALIGNMENT, gui2::CENTER_ALIGNMENT);

			guiLib.makeOwnership(
				guiLib.wid_container.frame_widgets[ability_id + "_InfoFrame"].first,
				guiLib.wid_container.text_label_widgets[ability_id + "_InfoLabel"].first
			);

			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			// SET DISABLED

			this->guiLib.wid_container.frame_widgets[ability_id + "_InfoFrame"].second->disabled = true;
			//this->guiLib.wid_container.text_label_widgets[ability_id + "_InfoLabel"].second->disabled = true;
			//this->guiLib.wid_container.frame_widgets[ability_id].second->disabled = true;

			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			// BUTTON HOVER FUNC FOR OPTION BUTTON

			auto hover_func = [option, ability_id, this]()
				{
					this->guiLib.wid_container.frame_widgets[ability_id + "_InfoFrame"].second->disabled = false;
					this->guiLib.wid_container.text_label_widgets[ability_id + "_InfoLabel"].second->disabled = false;

					this->guiLib.wid_container.frame_widgets[ability_id + "_InfoFrame"].second->reposition(this->mousePos.x, this->mousePos.y);
				};

			this->guiLib.wid_container.button_widgets[ability_id + "_option_button"].second->subscribeToHoverEvent(hover_func);
		}

		++c;
	}

	std::cout << "PRINTING HIERARCHY\n";
	guiLib.printHierarchy(0, std::make_shared<gui2::Widget>(guiLib.renderHead.second));

	gui_manager.addFrame(
		{ "MENU_FRAME",
		{100, 800}, 3,
		{1600, 200} },
		8,
		"MENU_TILE_MAP"
	);

	// initialize attack button
	gui_manager.addImageButton(
		{ "ATTACK_BUTTON",
		{ 100, 650 }, 1, { 128, 128 } },
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		{ 64, 64 },
		this->textures["ATTACK_ICON"]
	);

	// initialize item button
	gui_manager.addImageButton(
		{ "ITEM_BUTTON",
		{ 250, 650 }, 1, { 128, 128 } },
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		{ 64, 64 },
		this->textures["ITEM_ICON"]
	);

	// initialize magic button
	gui_manager.addImageButton(
		{ "MAGIC_BUTTON",
		{ 400, 650 }, 2, { 128, 128 } },
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		{ 64, 64 },
		this->textures["MAGIC_ICON"]
	);

	gui_manager.addTextList(
		{ "ATTACK_OPTIONS",
		{100, 800}, 3,
		{1600, 200} },
		10.f, 10.f,
		160.f, 160.f
	);

	auto func = std::bind(&gui::UIObject::updateFromTween, gui_manager.imageButtons["MAGIC_BUTTON"],
		std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5);

	gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->createTransformBatch(
		func,
		gui_manager.imageButtons["MAGIC_BUTTON"]->getInternalId(),
		1,
		{
			{400, 650}, {1,1}, sf::Color::White,
			{800, 900}, {1,1}, sf::Color::Blue
		},
		500.f,
		EASING_LINEAR_IN_OUT,
		PLAY_ONCE
	);

	gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->createTransformBatch(
		func,
		gui_manager.imageButtons["MAGIC_BUTTON"]->getInternalId(),
		1,
		{
			{800, 900}, {1,1}, sf::Color::Blue,
			{400, 650}, {1,1}, sf::Color::White
		},
		500.f,
		EASING_LINEAR_IN_OUT,
		PLAY_ONCE
	);

	gui_manager.addTextFrameToList(
		"telekiss",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"Telekiss",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"rockthrow",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"Copy EBM",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"shield",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"90% Shield",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"magic",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"MPL 5",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"darkserpent",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"Serpent",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"doom",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"x100 UD",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"portal",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"Zeruel Home",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"beam",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"Beam Magic",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"telekiss",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"Telekiss",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"rockthrow",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"Copy EBM",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"shield",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"90% Shield",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"magic",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"MPL 5",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"darkserpent",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"Serpent",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"doom",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"x100 UD",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"portal",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"Zeruel Home",
		8.f,
		"MENU_TILE_MAP"
	);

	gui_manager.addTextFrameToList(
		"beam",
		"ATTACK_OPTIONS",
		21.f,
		font,
		"Beam Magic",
		8.f,
		"MENU_TILE_MAP"
	);
}

void BattleUI::onEnemyTurnStart()
{
	auto func = std::bind(&gui::UIObject::updateFromTween, gui_manager.imageButtons["ITEM_BUTTON"],
		std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5);

	auto func2 = std::bind(&gui::UIObject::updateFromTween, gui_manager.imageButtons["ATTACK_BUTTON"],
		std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5);

	gui_manager.imageButtons["ATTACK_BUTTON"]->tweenComp->createTransformBatch(
		func2,
		gui_manager.imageButtons["ATTACK_BUTTON"]->getInternalId(),
		1,
		{
			{100, 650}, {1,1}, sf::Color::White,
			{100, 850}, {1,1}, sf::Color::White
		},
		200.f,
		EASING_LINEAR_IN_OUT,
		PLAY_ONCE
	);

	gui_manager.imageButtons["ITEM_BUTTON"]->tweenComp->createTransformBatch(
		func,
		gui_manager.imageButtons["ITEM_BUTTON"]->getInternalId(),
		1,
		{
			{250, 650}, {1,1}, sf::Color::White,
			{250, 850}, {1,1}, sf::Color::White
		},
		200.f,
		EASING_LINEAR_IN_OUT,
		PLAY_ONCE
	);

	gui_manager.imageButtons["ITEM_BUTTON"]->disabled = true;
	gui_manager.imageButtons["ATTACK_BUTTON"]->disabled = true;
}

void BattleUI::onPlayerTurnStart()
{
	auto func = std::bind(&gui::UIObject::updateFromTween, gui_manager.imageButtons["ITEM_BUTTON"],
		std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5);

	auto func2 = std::bind(&gui::UIObject::updateFromTween, gui_manager.imageButtons["ATTACK_BUTTON"],
		std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5);

	gui_manager.imageButtons["ATTACK_BUTTON"]->tweenComp->createTransformBatch(
		func2,
		gui_manager.imageButtons["ATTACK_BUTTON"]->getInternalId(),
		1,
		{
			{100, 850}, {1,1}, sf::Color::White,
			{100, 650}, {1,1}, sf::Color::White
		},
		200.f,
		EASING_LINEAR_IN_OUT,
		PLAY_ONCE
	);

	gui_manager.imageButtons["ITEM_BUTTON"]->tweenComp->createTransformBatch(
		func,
		gui_manager.imageButtons["ITEM_BUTTON"]->getInternalId(),
		1,
		{
			{250, 850}, {1,1}, sf::Color::White,
			{250, 650}, {1,1}, sf::Color::White
		},
		200.f,
		EASING_LINEAR_IN_OUT,
		PLAY_ONCE
	);

	gui_manager.imageButtons["ITEM_BUTTON"]->disabled = false;
	gui_manager.imageButtons["ATTACK_BUTTON"]->disabled = false;
}

void BattleUI::init(const std::array<std::vector<Ability>, 2> player_abilities)
{
	this->player_abilities = player_abilities;
	this->mousePos = { 0.f, 0.f };

	initResources();
	initGui();
}

BattleUI::BattleUI()
{
	//init();
}

BattleUI::~BattleUI()
{
	gui_manager.~GuiManager();
	this->textures.clear();
}

void BattleUI::addAttackOption(std::string name)
{
}

void BattleUI::addItemOption(std::string name)
{
}

void BattleUI::addMagicOption(std::string name)
{
}

void BattleUI::update(const sf::Vector2f& mousePos, const float& dt, std::function<std::shared_ptr<BattleEntity>(std::string name)> getBattleEntity)
{
	this->mousePos = mousePos;
	turn_independent_queue.executeQueue(getBattleEntity);
	gui_manager.update(mousePos, dt);
	guiLib.update(mousePos);

	/*
	if (guiLib.wid_container.button_widgets["Status Poison_option_button"].second->buttonState == gui2::BTN_IDLE)
	{
		this->guiLib.wid_container.frame_widgets["Status Poison_InfoFrame"].second->disabled = true;
		this->guiLib.wid_container.text_label_widgets["Status Poison_InfoLabel"].second->disabled = true;
	}

	if (guiLib.wid_container.button_widgets["Status Doom_option_button"].second->buttonState == gui2::BTN_IDLE)
	{
		this->guiLib.wid_container.frame_widgets["Status Doom_InfoFrame"].second->disabled = true;
		this->guiLib.wid_container.text_label_widgets["Status Doom_InfoLabel"].second->disabled = true;
	}

	if (guiLib.wid_container.button_widgets["Status Petrify_option_button"].second->buttonState == gui2::BTN_IDLE)
	{
		this->guiLib.wid_container.frame_widgets["Status Petrify_InfoFrame"].second->disabled = true;
		this->guiLib.wid_container.text_label_widgets["Status Petrify_InfoLabel"].second->disabled = true;
	}
	*/
}

void BattleUI::render(sf::RenderTarget& target)
{
	gui_manager.render(target);
	guiLib.render(target);
}
