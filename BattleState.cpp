#include "stdafx.h"
#include "BattleState.h"


void BattleUI::updateTurnDependentQueue(std::function<BattleEntity*(std::string name)> getBattleEntity)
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

	gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->createTween(
		gui_manager.imageButtons["MAGIC_BUTTON"]->getInternalId(),
		{
			400,
			650,
			1,
			1,
			(float)sf::Color::White.r,
			(float)sf::Color::White.g,
			(float)sf::Color::White.b,
			(float)sf::Color::White.a,
		},
		{
			800,
			900,
			1,
			1,
			(float)sf::Color::Blue.r,
			(float)sf::Color::Blue.g,
			(float)sf::Color::Blue.b,
			(float)sf::Color::Blue.a,
		},
		1,
		EASING_LINEAR_IN_OUT,
		500.f,
		PLAY_ONCE
	);

	gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->createTween(
		gui_manager.imageButtons["MAGIC_BUTTON"]->getInternalId(),
		{
			800,
			900,
			1,
			1,
			(float)sf::Color::Blue.r,
			(float)sf::Color::Blue.g,
			(float)sf::Color::Blue.b,
			(float)sf::Color::Blue.a,
		},
		{
			400,
			650,
			1,
			1,
			(float)sf::Color::White.r,
			(float)sf::Color::White.g,
			(float)sf::Color::White.b,
			(float)sf::Color::White.a,
		},
		1,
		EASING_LINEAR_IN_OUT,
		500.f,
		PLAY_ONCE
	);
}

void BattleUI::onEnemyTurnStart()
{
	gui_manager.imageButtons["ATTACK_BUTTON"]->tweenComp->createTween(
		gui_manager.imageButtons["ATTACK_BUTTON"]->getInternalId(),
		{
			100,
			650,
			1,
			1,
			(float)sf::Color::White.r,
			(float)sf::Color::White.g,
			(float)sf::Color::White.b,
			(float)sf::Color::White.a,
		},
		{
			100,
			850,
			1,
			1,
			(float)sf::Color::White.r,
			(float)sf::Color::White.g,
			(float)sf::Color::White.b,
			(float)sf::Color::White.a,
		},
		1,
		EASING_LINEAR_IN_OUT,
		200.f,
		PLAY_ONCE
	);

	gui_manager.imageButtons["ITEM_BUTTON"]->tweenComp->createTween(
		gui_manager.imageButtons["ITEM_BUTTON"]->getInternalId(),
		{
			250,
			650,
			1,
			1,
			(float)sf::Color::White.r,
			(float)sf::Color::White.g,
			(float)sf::Color::White.b,
			(float)sf::Color::White.a,
		},
		{
			250,
			850,
			1,
			1,
			(float)sf::Color::White.r,
			(float)sf::Color::White.g,
			(float)sf::Color::White.b,
			(float)sf::Color::White.a,
		},
		1,
		EASING_LINEAR_IN_OUT,
		200.f,
		PLAY_ONCE
	);

	gui_manager.imageButtons["ITEM_BUTTON"]->disabled = true;
	gui_manager.imageButtons["ATTACK_BUTTON"]->disabled = true;
}

void BattleUI::onPlayerTurnStart()
{

	gui_manager.imageButtons["ATTACK_BUTTON"]->tweenComp->createTween(
		gui_manager.imageButtons["ATTACK_BUTTON"]->getInternalId(),
		{
			100,
			850,
			1,
			1,
			(float)sf::Color::White.r,
			(float)sf::Color::White.g,
			(float)sf::Color::White.b,
			(float)sf::Color::White.a,
		},
		{
			100,
			650,
			1,
			1,
			(float)sf::Color::White.r,
			(float)sf::Color::White.g,
			(float)sf::Color::White.b,
			(float)sf::Color::White.a,
		},
		1,
		EASING_LINEAR_IN_OUT,
		200.f,
		PLAY_ONCE
	);

	gui_manager.imageButtons["ITEM_BUTTON"]->tweenComp->createTween(
		gui_manager.imageButtons["ITEM_BUTTON"]->getInternalId(),
		{
			250,
			850,
			1,
			1,
			(float)sf::Color::White.r,
			(float)sf::Color::White.g,
			(float)sf::Color::White.b,
			(float)sf::Color::White.a,
		},
		{
			250,
			650,
			1,
			1,
			(float)sf::Color::White.r,
			(float)sf::Color::White.g,
			(float)sf::Color::White.b,
			(float)sf::Color::White.a,
		},
		1,
		EASING_LINEAR_IN_OUT,
		200.f,
		PLAY_ONCE
	);

	gui_manager.imageButtons["ITEM_BUTTON"]->disabled = false;
	gui_manager.imageButtons["ATTACK_BUTTON"]->disabled = false;
}

void BattleUI::init(const std::array<std::vector<Ability>, MAX_PLAYERS> player_abilities)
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

void BattleUI::update(const sf::Vector2f& mousePos, const float& dt, std::function<BattleEntity*(std::string name)> getBattleEntity)
{
	this->mousePos = mousePos;
	turn_independent_queue.executeQueue(getBattleEntity);
	gui_manager.update(mousePos, dt);
	gui2::GuiLib::update(mousePos);
}

void BattleUI::render(sf::RenderTarget& target)
{
	gui_manager.render(target);
	gui2::GuiLib::render(target);
}


void BattleState::initVariables() {
	this->stateView = new sf::View(sf::FloatRect({ 0.f, 0.f }, { 1920.f, 1080.f }));
}

void BattleState::initBackground() {

}

void BattleState::initFonts() {
	if (!this->font.openFromFile("Fonts/VERDANA.ttf")) {
		throw("ERROR : EDITOR_STATE : COULD NOT LOAD FONT");
	}
}

void BattleState::initText()
{
}

void BattleState::initKeybinds()
{
	std::ifstream ifs("Config/editorstate_keybinds.ini");

	if (ifs.is_open()) {
		std::string keybind = "";
		std::string key = "";
		while (ifs >> keybind >> key)
			this->keybinds[keybind] = this->stateData->supportedKeys->at(key);
	}

	ifs.close();
}

void BattleState::initTextures()
{
	this->bg1.setSize(
		sf::Vector2f(
			static_cast<float>(this->stateData->gfxSettings->baseResolution.size.x),
			static_cast<float>(this->stateData->gfxSettings->baseResolution.size.y)
		)
	);

	this->bg2.setSize(
		sf::Vector2f(
			static_cast<float>(this->stateData->gfxSettings->baseResolution.size.x),
			static_cast<float>(this->stateData->gfxSettings->baseResolution.size.y)
		)
	);

	if (!this->textures["bg_1"].loadFromFile("Resources/Images/Backgrounds/btl_1.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD BACKGROUND_1 TEXTURE";

	if (!this->textures["bg_2"].loadFromFile("Resources/Images/Backgrounds/btl_2.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD BACKGROUN-2 TEXTURE";

	this->bg1.setTexture(&this->textures["bg_1"]);
	this->bg2.setTexture(&this->textures["bg_2"]);

	if (!this->textures["ATTACK_ICON"].loadFromFile("Resources/Images/Icons/attack_icon_atlas.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD ATTACK_ICON TEXTURE";

	if (!this->textures["ITEM_ICON"].loadFromFile("Resources/Images/Icons/item_icon_atlas.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD ITEM_ICON TEXTURE";

	if (!this->textures["MAGIC_ICON"].loadFromFile("Resources/Images/Icons/magic_icon_atlas.png"))
		throw "ERROR::GAME_STATE::FAILED TO LOAD MAGIC_ICON TEXTURE";

	if (!this->textures["THE_ONE"].loadFromFile("Resources/Images/Sprites/the_one_white_3.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD ATTACK_ICON TEXTURE";

	if (!this->textures["BLUE_SLIME"].loadFromFile("Resources/Images/Sprites/slime_sprite.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD ATTACK_ICON TEXTURE";

	if (!this->textures["BLAST"].loadFromFile("Resources/Images/Sprites/lucivilis.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD ATTACK_ICON TEXTURE";
}

void BattleState::initPauseMenu()
{
	this->pmenu = new PauseMenu(this->stateData->gfxSettings->baseResolution, this->font, 8, "MENU_TILE_MAP");
	this->pmenu->addButton("QUIT", 900.f, "Quit");
}

void BattleState::initGui()
{
	ui.init(this->player_abilities);

	gui2::GuiLib::createList(
		"TestList",
		{ 100, 800 },
		20,
		{ 1600, 200 },
		10.f, 10.f,
		100.f, 100.f
	);

	gui2::GuiLib::createFrame(
		"TestListBase",
		{ 100, 800 },
		2,
		{ 1600, 200 },
		8,
		*ResourceRegistry::getTextureAtlas("MENU_TILE_MAP")
	);

	gui2::GuiLib::makeOwnership(
		gui2::GuiLib::frame_widgets["TestListBase"].first,
		gui2::GuiLib::list_widgets["TestList"].first
	);

	int  c = 0;
	for (auto& ability_options : this->player_abilities)
	{
		std::string plr_id = "plr_" + std::to_string(c);

		for (auto& option : ability_options)
		{
			std::string ability_id = plr_id + "_" + std::to_string(option.id);

			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			// OPTION

			gui2::GuiLib::createFrame(
				ability_id,
				{ 0.f, 0.f },
				4,
				{ 100.f, 100.f },
				8.f,
				*ResourceRegistry::getTextureAtlas("MENU_TILE_MAP")
			);

			gui2::GuiLib::createTextLabel(
				ability_id + "_option_label",
				{ 0.f, 0.f },
				5,
				{ 100.f, 100.f },
				16,
				this->font,
				option.name
			);

			gui2::GuiLib::createButton(
				ability_id + "_option_button",
				{ 0.f, 0.f },
				6,
				{ 100.f, 100.f }
			);

			gui2::GuiLib::text_label_widgets[ability_id + "_option_label"].second->setAlignment(gui2::CENTER_ALIGNMENT, gui2::CENTER_ALIGNMENT);

			gui2::GuiLib::makeOwnership(
				gui2::GuiLib::frame_widgets[ability_id].first,
				gui2::GuiLib::text_label_widgets[ability_id + "_option_label"].first
			);

			gui2::GuiLib::makeOwnership(
				gui2::GuiLib::frame_widgets[ability_id].first,
				gui2::GuiLib::button_widgets[ability_id + "_option_button"].first
			);

			gui2::GuiLib::makeOwnership(
				gui2::GuiLib::list_widgets["TestList"].first,
				gui2::GuiLib::frame_widgets[ability_id].first
			);

			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			// INFO BOX

			gui2::GuiLib::createFrame(
				ability_id + "_InfoFrame",
				{ 120, 490 },
				7,
				{ 200.f, 100.f },
				8.f,
				*ResourceRegistry::getTextureAtlas("MENU_TILE_MAP")
			);

			gui2::GuiLib::createTextLabel(
				ability_id + "_InfoLabel",
				{ 120, 490 },
				8,
				{ 200.f, 100.f },
				16,
				this->font,
				option.desc
			);

			gui2::GuiLib::text_label_widgets[ability_id + "_InfoLabel"].second->setAlignment(gui2::CENTER_ALIGNMENT, gui2::CENTER_ALIGNMENT);

			gui2::GuiLib::makeOwnership(
				gui2::GuiLib::frame_widgets[ability_id + "_InfoFrame"].first,
				gui2::GuiLib::text_label_widgets[ability_id + "_InfoLabel"].first
			);

			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			// SET DISABLED

			gui2::GuiLib::frame_widgets[ability_id + "_InfoFrame"].second->disabled = true;
			gui2::GuiLib::frame_widgets[ability_id].second->disabled = true;

			gui2::GuiLib::makeOwnership(
				gui2::GuiLib::frame_widgets["TestListBase"].first,
				gui2::GuiLib::frame_widgets[ability_id].first
			);

			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			// BUTTON HOVER FUNC FOR OPTION BUTTON

			auto hover_func = [ability_id, this]()
				{
					gui2::GuiLib::frame_widgets[ability_id + "_InfoFrame"].second->disabled = false;
					gui2::GuiLib::frame_widgets[ability_id + "_InfoFrame"].second->reposition(this->mousePosView.x, this->mousePosView.y);
					gui2::GuiLib::frame_widgets[ability_id].second->recolor(sf::Color(255, 215, 0));
				};

			auto hover_end_func = [ability_id, this]()
				{
					gui2::GuiLib::frame_widgets[ability_id + "_InfoFrame"].second->disabled = true;
					gui2::GuiLib::frame_widgets[ability_id].second->recolor(sf::Color(255, 255, 255));
				};

			gui2::GuiLib::button_widgets[ability_id + "_option_button"].second->subscribeToHoverStartEvent(hover_func);
			gui2::GuiLib::button_widgets[ability_id + "_option_button"].second->subscribeToHoverEndEvent(hover_end_func);

			//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

			auto press_func = [c, ability_id, this]()
				{
					auto pos = this->enemies.at(0).second.getPosition();

					std::cout << "PRESSED\n";

					this->players.at(c).second.abilityChosen = true;
					this->incrementPlayerSelection();

					uint16_t rand_multiplier = Randomizer::getRandomNumber() % 100;
					auto damage = 40.f * (rand_multiplier / 10.f);

					std::shared_ptr<AnimationCommand> command = std::shared_ptr<AnimationCommand>(
						new AnimationCommand(
							true,
							this->players.at(c).first,
							"Amon",
							"THE_ONE_ATTACK"
						)
					);

					std::shared_ptr<AttackCommand> attack = std::shared_ptr<AttackCommand>(
						new AttackCommand(
							false,
							this->players.at(c).first,
							"Amon",
							damage
						)
					);

					std::shared_ptr<ShakeCommand> shake = std::shared_ptr<ShakeCommand>(
						new ShakeCommand(
							true,
							this->players.at(c).first,
							"Amon",
							pos,
							{ 15.f, 0.f },
							SHAKE_RIGHT,
							40.f
						)
					);

					std::shared_ptr<DamageDisplayCommand> dmg_disp = std::shared_ptr<DamageDisplayCommand>(
						new DamageDisplayCommand(
							false,
							this->players.at(c).first,
							"Amon",
							this->font,
							damage
						)
					);

					ui.turn_dependent_queue.pushIntoQueue(command);
					ui.turn_dependent_queue.pushIntoQueue(attack);
					ui.turn_dependent_queue.pushIntoQueue(shake);
					ui.turn_dependent_queue.pushIntoQueue(dmg_disp);
				};

			gui2::GuiLib::button_widgets[ability_id + "_option_button"].second->subscribeToPressEvent(press_func);
		}

		++c;
	}

	std::cout << "PRINTING HIERARCHY\n\n";
	gui2::GuiLib::printHierarchy(0, gui2::GuiLib::renderHead.second);

	gui2::GuiLib::createTextLabel(
		"CurrentPlayerLabel",
		{0, 0},
		10,
		{300.f, 80.f},
		16,
		this->font,
		"Current Player : " + std::to_string(this->selectedPlayer)
	);

	gui2::GuiLib::createTextLabel(
		"Plr1HP",
		{ 350, 0 },
		10,
		{ 300.f, 80.f },
		16,
		this->font,
		"The One HP : "
	);

	gui2::GuiLib::createTextLabel(
		"Plr2HP",
		{ 700, 0 },
		10,
		{ 300.f, 80.f },
		16,
		this->font,
		"The Two HP : "
	);

	auto ATTACK_FUNC = [this]() {
		if (this->turn_status != TURN_STARTED && this->getTurnType() == TURN_PLAYER)
		{
			std::cout << "TURN STARTED\n";
			this->turn_status = TURN_STARTED;

			ui.onEnemyTurnStart();
		}
	};

	/*
	uint16_t rand_multiplier = Randomizer::getRandomNumber() % 100;
	auto damage = 5.f * (rand_multiplier / 10.f);

	std::shared_ptr<AnimationCommand> command = std::shared_ptr<AnimationCommand>(
		new AnimationCommand(
			true,
			this->players.at(this->selectedPlayer).first,
			"Amon",
			"THE_ONE_ATTACK"
		)
	);

	std::shared_ptr<AttackCommand> attack = std::shared_ptr<AttackCommand>(
		new AttackCommand(
			false,
			this->players.at(this->selectedPlayer).first,
			"Amon",
			damage
		)
	);

	std::cout << "ANIMATION ADDED" << "\n";

	std::shared_ptr<ShakeCommand> shake = std::shared_ptr<ShakeCommand>(
		new ShakeCommand(
			false,
			this->players.at(this->selectedPlayer).first,
			"Amon",
			{ 15.f, 0.f },
			SHAKE_RIGHT,
			40.f
		)
	);

	std::shared_ptr<DelayCommand> delay = std::shared_ptr<DelayCommand>(
		new DelayCommand(
			true,
			this->players.at(this->selectedPlayer).first,
			"Amon",
			200.f
		)
	);

	std::shared_ptr<DamageDisplayCommand> dmg_disp = std::shared_ptr<DamageDisplayCommand>(
		new DamageDisplayCommand(
			false,
			this->players.at(this->selectedPlayer).first,
			"Amon",
			this->font,
			damage
		)
	);

	ui.turn_dependent_queue.pushIntoQueue(command);
	ui.turn_dependent_queue.pushIntoQueue(attack);
	ui.turn_dependent_queue.pushIntoQueue(shake);
	ui.turn_dependent_queue.pushIntoQueue(delay);
	ui.turn_dependent_queue.pushIntoQueue(dmg_disp);

	std::cout << this->players.at(this->selectedPlayer).first << " will do " << std::to_string(5.f * (rand_multiplier / 10.f)) << " damage!\n";
	*/

	//ui.gui_manager.imageButtons["ATTACK_BUTTON"]->subscribeToPressEvent(ATTACK_FUNC);
}

void BattleState::addPlayers()
{
	float y = 250.f;
	int i = 0;

	for (auto& player : EntityManager::players)
	{
		ModifierComponent comp{};

		comp.phenotypes[ptm_k::HEALTH] = 100.f;
		comp.phenotypes[ptm_k::MAX_HEALTH] = 100.f;

		auto btl_plr = BattlePlayer(
			{ 100.f, y },
			comp,
			this->textures["THE_ONE"],
			{ 160.f, 160.f },
			player.second
		);

		btl_plr.addAbilityList(player_abilities[i]);

		btl_plr.animComp.addAnimation("THE_ONE_ATTACK", 12.f, 16, 0, 26, 0, 160, 160);
		btl_plr.animComp.addAnimation("THE_ONE_IDLE", 12.f, 0, 0, 9, 0, 160, 160);
		btl_plr.animComp.addAnimation("THE_ONE_HURT", 12.f, 0, 1, 8, 1, 160, 160);
		btl_plr.animComp.addToQueue("THE_ONE_IDLE", false, LOOP, -1);

		this->players.emplace_back(std::make_pair(player.first, btl_plr));

		y += 200.f;
		++i;
	}
}

void BattleState::addEnemies(sf::Texture& enemyTexture)
{
	auto modifier = ModifierComponent();

	modifier.phenotypes[ptm_k::MAX_HEALTH] = 10000.f;
	modifier.phenotypes[ptm_k::HEALTH] = 10000.f;
	modifier.phenotypes[ptm_k::BITE_DAMAGE] = 1.f;

	auto enemy = BattleEntity(
		0,
		{ 1400.f, 200.f },
		modifier,
		enemyTexture,
		{ 160.f, 160.f }
	);

	//enemy.animComp.addAnimation("SLIME_IDLE", 120.f, 0, 0, 9, 0, 500, 500);
	//enemy.animComp.addAnimation("SLIME_ATTACK", 12.f, 7, 0, 14, 0, 160, 160);
	enemy.animComp.addAnimation("SLIME_IDLE", 120.f, 0, 0, 0, 0, 320, 320);
	enemy.animComp.addAnimation("SLIME_ATTACK", 12.f, 0, 0, 0, 0, 320, 320);
	enemy.animComp.addToQueue("SLIME_IDLE", false, LOOP, -1);

	this->enemies.emplace_back(std::make_pair("Amon", enemy));
}

void BattleState::initActionQueue()
{
	this->turn_queue = std::make_unique<ActionQueue>( ActionQueue() );
}

void BattleState::initTurn()
{
	this->first_turn = TURN_PLAYER;
	this->second_turn = TURN_ENEMY;

	this->turn_count += 1;
}

BattleState::BattleState(StateData* stateData, sf::Font& font)
	: State(stateData), gui_manager() {
	this->initVariables();
	this->initBackground();
	this->initFonts();
	this->initText();
	this->initKeybinds();
	this->initTextures();
	this->initPauseMenu();
	this->initGui();

	this->initActionQueue();
	this->initTurn();

	//this->addPlayers();
	this->addEnemies(this->textures["BLAST"]);
	this->addPlayers();

	this->gui_manager.addTextLabel(
		{ "DEBUG_ENEMY_1",
		{1200, 100}, 1,
		{1, 1} },
		12, this->font, "meow_2"
	);

	this->gui_manager.addTextLabel(
		{ "TURN_INFO",
		{700, 100}, 1,
		{1, 1}},
		12, this->font, "meow_2"
	);
}

BattleState::~BattleState() {
	gui_manager.~GuiManager();
	
	for (auto& enemy : enemies) {
		enemy.second.~BattleEntity();
	}

	delete this->pmenu;
}




void BattleState::playerTurn()
{

}

void BattleState::enemyTurn()
{
	sf::Vector2f pos[] = {
		this->players.at(0).second.getPosition(),
		this->players.at(1).second.getPosition()
	};

	for (int i = 0; i != 20; i++)
	{
		uint16_t plr = Randomizer::getRandomNumber() % MAX_PLAYERS;
		auto damage = this->enemies.at(0).second.getModifierComp().phenotypes[ptm_k::BITE_DAMAGE] * 100000;

		std::shared_ptr<DelayCommand> delay = std::shared_ptr<DelayCommand>(
			new DelayCommand(
				true,
				"Amon",
				this->players.at(plr).first,
				100.f
			)
		);

		ui.turn_dependent_queue.pushIntoQueue(delay);

		std::shared_ptr<AnimationCommand> command = std::shared_ptr<AnimationCommand>(
			new AnimationCommand(
				false,
				"Amon",
				this->players.at(plr).first,
				"SLIME_ATTACK"
			)
		);

		ui.turn_dependent_queue.pushIntoQueue(command);

		std::shared_ptr<AttackCommand> attack = std::shared_ptr<AttackCommand>(
			new AttackCommand(
				false,
				"Amon",
				this->players.at(plr).first,
				damage
			)
		);

		std::shared_ptr<ShakeCommand> shake = std::shared_ptr<ShakeCommand>(
			new ShakeCommand(
				true,
				"Amon",
				this->players.at(plr).first,
				pos[plr],
				{ 15.f, 15.f },
				SHAKE_LEFT,
				20.f
			)
		);

		std::shared_ptr<AnimationCommand> command2 = std::shared_ptr<AnimationCommand>(
			new AnimationCommand(
				false,
				this->players.at(plr).first,
				"Amon",
				"THE_ONE_HURT"
			)
		);

		std::shared_ptr<DamageDisplayCommand> dmg_disp = std::shared_ptr<DamageDisplayCommand>(
			new DamageDisplayCommand(
				false,
				"Amon",
				this->players.at(plr).first,
				this->font,
				damage
			)
		);

		ui.turn_dependent_queue.pushIntoQueue(attack);
		ui.turn_dependent_queue.pushIntoQueue(shake);
		ui.turn_dependent_queue.pushIntoQueue(command2);
		ui.turn_dependent_queue.pushIntoQueue(dmg_disp);
	}
}








void BattleState::updateInput(const float& dt)
{
	if (InputManager::returnKeyAction(sf::Keyboard::Key(this->keybinds.at("CLOSE"))) == INPUT_PRESSED) {
		if (!this->paused)
			this->pauseState();
		else
			this->unpauseState();
	}
}

void BattleState::updateGui()
{
	auto func = std::bind(&BattleState::getBattleEntity, this,
		std::placeholders::_1);

	ui.update(this->mousePosView, 0.f, func);
	gui_manager.update(this->mousePosView, 0.f);

	std::stringstream ss;

	ss << "NAME : " << "The One " << "HEALTH : " << this->players.at(0).second.getModifierComp().phenotypes[ptm_k::HEALTH] << " / " << this->players.at(0).second.getModifierComp().phenotypes[ptm_k::MAX_HEALTH];

	gui2::GuiLib::text_label_widgets["Plr1HP"].second->setString(ss.str());

	ss.str("");
	ss.clear();

	ss << "NAME : " << "The Two " << "HEALTH : " << this->players.at(1).second.getModifierComp().phenotypes[ptm_k::HEALTH] << " / " << this->players.at(1).second.getModifierComp().phenotypes[ptm_k::MAX_HEALTH];

	gui2::GuiLib::text_label_widgets["Plr2HP"].second->setString(ss.str());

	ss.str("");
	ss.clear();

	ss << "NAME : " << "Lucivilis\n" << "HEALTH : " << this->enemies.at(0).second.getModifierComp().phenotypes[ptm_k::HEALTH] << " / " << this->enemies.at(0).second.getModifierComp().phenotypes[ptm_k::MAX_HEALTH];

	this->gui_manager.textLabels["DEBUG_ENEMY_1"]->setString(ss.str());

	ss.str("");
	ss.clear();

	if (this->turn_status == TURN_STARTED)
	{
		ss << "TURN STATUS : TURN STARTED\n";
	}
	else if (this->turn_status == TURN_UNSTARTED)
	{
		ss << "TURN STATUS : TURN UNSTARTED\n";
	}

	if (this->getTurnType() == TURN_ENEMY)
	{
		ss << "TURN TYPE : TURN ENEMY\n";
	}
	else if (this->getTurnType() == TURN_PLAYER)
	{
		ss << "TURN TYPE : TURN PLAYER\n";
	}

	this->gui_manager.textLabels["TURN_INFO"]->setString(ss.str());

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////// bring the buttons back out once queue is played ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	if (ui.gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->isQueuePlayed() == true)
	{

		ui.gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->createTween(
			ui.gui_manager.imageButtons["MAGIC_BUTTON"]->getInternalId(),
			{
				400,
				650,
				1,
				1,
				(float)sf::Color::White.r,
				(float)sf::Color::White.g,
				(float)sf::Color::White.b,
				(float)sf::Color::White.a,
			},
			{
				800,
				900,
				1,
				1,
				(float)sf::Color::Blue.r,
				(float)sf::Color::Blue.g,
				(float)sf::Color::Blue.b,
				(float)sf::Color::Blue.a,
			},
			1,
			EASING_LINEAR_IN_OUT,
			500.f,
			PLAY_ONCE
		);

		ui.gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->createTween(
			ui.gui_manager.imageButtons["MAGIC_BUTTON"]->getInternalId(),
			{
				800,
				900,
				1,
				1,
				(float)sf::Color::Blue.r,
				(float)sf::Color::Blue.g,
				(float)sf::Color::Blue.b,
				(float)sf::Color::Blue.a,
			},
			{
				400,
				650,
				1,
				1,
				(float)sf::Color::White.r,
				(float)sf::Color::White.g,
				(float)sf::Color::White.b,
				(float)sf::Color::White.a,
			},
			1,
			EASING_LINEAR_IN_OUT,
			500.f,
			PLAY_ONCE
		);
	}

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	gui2::GuiLib::update(this->mousePosView);
	this->updateAbilityMenu();
}

void BattleState::updatePauseMenuButtons(const float& dt)
{
	if (this->pmenu->isButtonPressed("QUIT")) {
		this->endState();
	}
}

void BattleState::incrementPlayerSelection()
{
	int available_plr = this->selectedPlayer + 1;

	for (int available_plr = this->selectedPlayer + 1; available_plr != this->selectedPlayer; ++available_plr)
	{
		if (available_plr == this->player_abilities.size())
			available_plr = 0;

		if (available_plr == this->selectedPlayer)
			break;

		if (!this->players.at(available_plr).second.abilityChosen)
		{
			this->selectedPlayer = available_plr;
			break;
		}
	}

	int abilityUses = 0;
	for (auto& itr : this->players)
	{
		if (itr.second.abilityChosen == true)
			abilityUses++;
	}

	std::cout << "Ability Uses = " << abilityUses << "\n";

	if (abilityUses == this->player_abilities.size())
	{
		if (this->turn_status != TURN_STARTED && this->getTurnType() == TURN_PLAYER)
		{
			std::cout << "TURN STARTED\n";
			this->turn_status = TURN_STARTED;

			ui.onEnemyTurnStart();
		}
	}
}

void BattleState::updateAbilityMenu()
{
	std::string id1 = "plr_" + std::to_string(this->selectedPlayer);

	for (auto& option : this->player_abilities.at(selectedPlayer))
	{
		std::string ability_id = id1 + "_" + std::to_string(option.id);

		gui2::GuiLib::makeOwnership(
			gui2::GuiLib::
			list_widgets["TestList"].first,
			gui2::GuiLib::frame_widgets[ability_id].first
		);

		gui2::GuiLib::frame_widgets[ability_id].second->disabled = false;
	}

	for (int c = 0; c != this->player_abilities.size(); c++)
	{
		if (c == this->selectedPlayer)
			continue;

		std::string id2 = "plr_" + std::to_string(c);

		for (auto& option : this->player_abilities.at(c))
		{
			std::string ability_id = id2 + "_" + std::to_string(option.id);

			if (gui2::GuiLib::frame_widgets[ability_id].second->disabled == false)
			{
				gui2::GuiLib::makeOwnership(
					gui2::GuiLib::frame_widgets["TestListBase"].first,
					gui2::GuiLib::frame_widgets[ability_id].first
				);

				gui2::GuiLib::frame_widgets[ability_id].second->disabled = true;
				gui2::GuiLib::frame_widgets[ability_id + "_InfoFrame"].second->disabled = true;
			}
		}
	}

	gui2::GuiLib::text_label_widgets["CurrentPlayerLabel"].second->setString("Current Player : " + this->players.at(this->selectedPlayer).first);
}

void BattleState::updateTurns()
{
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////// TURN CODE ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	if (this->turn_status != TURN_STARTED)
	{
		if (this->turn_status == TURN_ENDED)
		{
			this->turn_status = TURN_UNSTARTED;
			this->selectedPlayer = 0;
			
			for (int i = 0; i < MAX_PLAYERS; i++)
			{
				this->players.at(i).second.abilityChosen = false;
			}
		}

		if (this->getTurnType() == TURN_PLAYER)
		{
			if (InputManager::returnKeyAction(sf::Keyboard::Key::Down) == INPUT_PRESSED)
			{
				this->incrementPlayerSelection();
			}
		}
		else if (this->getTurnType() == TURN_ENEMY)
		{
			this->enemyTurn();
			this->turn_status = TURN_STARTED;
		}
	}
	else if (this->turn_status == TURN_STARTED)
	{
		auto func = std::bind(&BattleState::getBattleEntity, this,
			std::placeholders::_1);

		ui.updateTurnDependentQueue(func);

		if (ui.turn_dependent_queue.getQueueInfo() == QUEUE_EXECUTION_FINISHED)
		{
			this->turn_status = TURN_ENDED;
			this->turn_count += 1;

			if (getTurnType() == TURN_PLAYER)
				ui.onPlayerTurnStart();

			for (auto& enemy : this->enemies)
			{
				enemy.second.animComp.addToQueue("SLIME_IDLE", false, LOOP, -1);
			}
			for (auto& plrs : this->players)
			{
				plrs.second.animComp.addToQueue("THE_ONE_IDLE", false, LOOP, -1);
			}
		}
	}

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
}

void BattleState::update(const float& dt)
{
	this->updateMousePositions();
	this->updateInput(dt);

	if (!this->paused) {
		this->updateGui();
		this->updateTurns();

		for (auto& player : players)
		{
			player.second.update(dt);
		}

		for (auto& enemy :enemies)
		{
			enemy.second.update(dt);
		}

	}
	else {
		this->pmenu->update(this->mousePosView);
		this->updatePauseMenuButtons(dt);
	}
}

void BattleState::renderGui(sf::RenderTarget& target)
{
	ui.render(target);
	gui_manager.render(target);
	gui2::GuiLib::render(target);
}

void BattleState::render(sf::RenderTarget* target)
{
	if (!target)
		target = this->stateData->renderTexture;

	target->setView(*this->stateView);

	target->draw(this->bg1);

	for (auto& enemy : this->enemies)
		enemy.second.render(*target);

	for (auto& player : this->players)
		player.second.render(*target);

	//target->draw(this->bg2);

	this->renderGui(*target);

	if (this->paused) {
		this->pmenu->render(*target);
	}
}
