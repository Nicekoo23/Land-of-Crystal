#include "stdafx.h"
#include "BattleState.h"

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
	if (!this->textures["ATTACK_ICON"].loadFromFile("Resources/Images/Icons/attack_icon_atlas.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD ATTACK_ICON TEXTURE";

	if (!this->textures["ITEM_ICON"].loadFromFile("Resources/Images/Icons/item_icon_atlas.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD ITEM_ICON TEXTURE";

	if (!this->textures["MAGIC_ICON"].loadFromFile("Resources/Images/Icons/magic_icon_atlas.png"))
		throw "ERROR::GAME_STATE::FAILED TO LOAD MAGIC_ICON TEXTURE";

	if (!this->textures["THE_ONE"].loadFromFile("Resources/Images/Sprites/the_one_white.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD ATTACK_ICON TEXTURE";

	if (!this->textures["BLUE_SLIME"].loadFromFile("Resources/Images/Sprites/slime_sprite.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD ATTACK_ICON TEXTURE";

	if (!this->textures["BLAST"].loadFromFile("Resources/Images/Sprites/barst_spritesheet.png"))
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

	auto ATTACK_FUNC = [&]() {
		uint16_t rand_multiplier = Randomizer::getRandomNumber() % 100;

		std::shared_ptr<AnimationCommand> command = std::shared_ptr<AnimationCommand>(
			new AnimationCommand(
				true,
				"The One",
				"Amon",
				"THE_ONE_ATTACK"
			)
			);

		std::shared_ptr<AttackCommand> attack = std::shared_ptr<AttackCommand>(
			new AttackCommand(
				false,
				"The One",
				"Amon",
				5.f * (rand_multiplier / 10.f)
			)
			);

		std::cout << "ANIMATION ADDED" << "\n";

		std::shared_ptr<ShakeCommand> shake = std::shared_ptr<ShakeCommand>(
			new ShakeCommand(
				false,
				"The One",
				"Amon",
				{15.f, 0.f},
				SHAKE_RIGHT,
				40.f
			)
			);

		std::shared_ptr<DelayCommand> delay = std::shared_ptr<DelayCommand>(
			new DelayCommand(
				true,
				"The One",
				"Amon",
				200.f
			)
			);

		ui.turn_dependent_queue.pushIntoQueue(command);
		ui.turn_dependent_queue.pushIntoQueue(attack);
		ui.turn_dependent_queue.pushIntoQueue(shake);
		ui.turn_dependent_queue.pushIntoQueue(delay);
	};

	ui.gui_manager.imageButtons["ATTACK_BUTTON"]->subscribeToPressEvent(ATTACK_FUNC);
}

void BattleState::addPlayers()
{
	float y = 100.f;
	int i = 0;

	for (auto player : EntityManager::players)
	{
		std::shared_ptr<ModifierComponent> comp = std::shared_ptr<ModifierComponent>(
			new ModifierComponent()
		);

		comp->phenotypes[ptm_k::HEALTH] = 100.f;
		comp->phenotypes[ptm_k::MAX_HEALTH] = 100.f;

		//std::cout << player.second->getTexture().getSize().x << "\n";
		this->players[player.first] = std::shared_ptr<BattlePlayer>(
			new BattlePlayer(
				{ 100.f, y },
				comp,
				this->textures["THE_ONE"],
				{ 160.f, 160.f },
				player.second
			)
		);

		this->players[player.first]->addAbilityList(player_abilities[i]);

		y += 200.f;

		this->players[player.first]->animComp->addAnimation("THE_ONE_ATTACK", 12.f, 16, 0, 26, 0, 160, 160);
		this->players[player.first]->animComp->addAnimation("THE_ONE_IDLE", 12.f, 0, 0, 9, 0, 160, 160);
		this->players[player.first]->animComp->addAnimation("THE_ONE_HURT", 12.f, 0, 1, 8, 1, 160, 160);
		this->players[player.first]->animComp->addToQueue("THE_ONE_IDLE", false, LOOP, -1);

		++i;
	}
}

void BattleState::addEnemies(sf::Texture& enemyTexture)
{
	auto modifier = std::shared_ptr<ModifierComponent>(
		new ModifierComponent()
	);

	modifier->phenotypes[ptm_k::MAX_HEALTH] = 100.f;
	modifier->phenotypes[ptm_k::HEALTH] = 100.f;
	modifier->phenotypes[ptm_k::BITE_DAMAGE] = 1.f;

	this->enemies["Amon"] = std::shared_ptr<BattleEntity>(
		new BattleEntity(
			0,
			{1500.f, 200.f},
			modifier,
			enemyTexture,
			{160.f, 160.f}
		)
	);


	this->enemies["Amon"]->animComp->addAnimation("SLIME_IDLE", 120.f, 0, 0, 9, 0, 500, 500);
	this->enemies["Amon"]->animComp->addAnimation("SLIME_ATTACK", 12.f, 7, 0, 14, 0, 160, 160);

	this->enemies["Amon"]->animComp->addToQueue("SLIME_IDLE", false, LOOP, -1);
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
		{ "DEBUG_PLAYER_1",
		{500, 100}, 1,
		{1, 1}},
		12, this->font, "meow_2"
	);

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
	
	for (auto enemy : enemies) {
		enemy.second.reset();
	}

	delete this->pmenu;
}




void BattleState::playerTurn()
{

}

void BattleState::enemyTurn()
{
	for (int i = 0; i != 6; i++)
	{
		std::shared_ptr<DelayCommand> delay = std::shared_ptr<DelayCommand>(
			new DelayCommand(
				true,
				"Amon",
				"The One",
				10.f
			)
		);

		ui.turn_dependent_queue.pushIntoQueue(delay);

		std::shared_ptr<AnimationCommand> command = std::shared_ptr<AnimationCommand>(
			new AnimationCommand(
				true,
				"Amon",
				"The One",
				"SLIME_ATTACK"
			)
		);

		ui.turn_dependent_queue.pushIntoQueue(command);

		std::shared_ptr<AttackCommand> attack = std::shared_ptr<AttackCommand>(
			new AttackCommand(
				false,
				"Amon",
				"The One",
				this->enemies["Amon"]->getModifierComp()->phenotypes[ptm_k::BITE_DAMAGE]
			)
		);

		std::shared_ptr<ShakeCommand> shake = std::shared_ptr<ShakeCommand>(
			new ShakeCommand(
				false,
				"Amon",
				"The One",
				{ 15.f, 15.f },
				SHAKE_LEFT,
				30.f
			)
		);

		std::shared_ptr<AnimationCommand> command2 = std::shared_ptr<AnimationCommand>(
			new AnimationCommand(
				false,
				"The One",
				"Amon",
				"THE_ONE_HURT"
			)
		);

		ui.turn_dependent_queue.pushIntoQueue(attack);
		ui.turn_dependent_queue.pushIntoQueue(shake);
		ui.turn_dependent_queue.pushIntoQueue(command2);
	}
}








void BattleState::updateInput(const float& dt)
{
	//std::cout << (uint16_t)InputManager::returnMouseButtonAction(sf::Mouse::Button::Right) << " Action \n";

	if (InputManager::returnKeyAction(sf::Keyboard::Key(this->keybinds.at("CLOSE"))) == INPUT_PRESSED) {
		if (!this->paused)
			this->pauseState();
		else
			this->unpauseState();
	}
}

void BattleState::updateGui()
{
	if (this->turn_status == TURN_ENDED)
		this->turn_status = TURN_UNSTARTED;

	auto func = std::bind(&BattleState::getBattleEntity, this,
		std::placeholders::_1);

	ui.update(this->mousePosView, 0.f, func);
	gui_manager.update(this->mousePosView, 0.f);

	//////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////// TURN CODE //////////////////////////////////////////

	if (this->turn_status != TURN_STARTED && this->getTurnType() == TURN_PLAYER)
	{
		if (InputManager::returnKeyAction(sf::Keyboard::Key::Z) == INPUT_PRESSED)
		{
			std::cout << "TURN STARTED" << "\n";
			this->turn_status = TURN_STARTED;

			ui.onEnemyTurnStart();
		}
	}
	else if (this->turn_status != TURN_STARTED && this->getTurnType() == TURN_ENEMY)
	{
		this->enemyTurn();
		this->turn_status = TURN_STARTED;
	}

	////////////////////////////////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////////////////////////////////

	std::stringstream ss;

	ss << "NAME : " << "The One\n" << "HEALTH : " << this->players["The One"]->getModifierComp()->phenotypes[ptm_k::HEALTH] << " / " << this->players["The One"]->getModifierComp()->phenotypes[ptm_k::MAX_HEALTH];

	this->gui_manager.textLabels["DEBUG_PLAYER_1"]->setString(ss.str());

	ss.str("");
	ss.clear();

	ss << "NAME : " << "Eldritch Slime\n" << "HEALTH : " << this->enemies["Amon"]->getModifierComp()->phenotypes[ptm_k::HEALTH] << " / " << this->enemies["Amon"]->getModifierComp()->phenotypes[ptm_k::MAX_HEALTH];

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

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////// bring the buttons back out once queue is played /////////////////////////////////////////

	if (ui.gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->isQueuePlayed() == true)
	{
		auto func = std::bind(&gui::UIObject::updateFromTween, ui.gui_manager.imageButtons["MAGIC_BUTTON"],
			std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5);

		ui.gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->createTransformBatch(
			func,
			ui.gui_manager.imageButtons["MAGIC_BUTTON"]->getInternalId(),
			1,
			{
				{400, 650}, {1,1}, sf::Color::White,
				{800, 900}, {1,1}, sf::Color::Blue
			},
			500.f,
			EASING_LINEAR_IN_OUT,
			PLAY_ONCE
		);

		ui.gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->createTransformBatch(
			func,
			ui.gui_manager.imageButtons["MAGIC_BUTTON"]->getInternalId(),
			1,
			{
				{800, 900}, {1,1}, sf::Color::Blue,
				{400, 650}, {1,1}, sf::Color::White
			},
			500.f,
			EASING_LINEAR_IN_OUT,
			PLAY_ONCE
		);
	}

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	if (InputManager::returnKeyAction(sf::Keyboard::Key::K) == INPUT_PRESSED)
	{
		ui.gui_manager.removeFrame("MENU_FRAME");
	}

	//tweenComp->playQueue(0.f);

	//this->gui_manager.imageButtons["MAGIC_BUTTON"]->reposition(this->gui_manager.imageButtons["MAGIC_BUTTON"]->getPosition()->x, tweenComp->getValue());
}

void BattleState::updatePauseMenuButtons(const float& dt)
{
	if (this->pmenu->isButtonPressed("QUIT")) {
		this->endState();
	}
}

void BattleState::updateTurns()
{
	if (this->turn_status == TURN_STARTED)
	{
		//std::cout << "EXECUTING" << "\n";
		auto func = std::bind(&BattleState::getBattleEntity, this,
			std::placeholders::_1);

		ui.updateTurnDependentQueue(func);

		if (ui.turn_dependent_queue.getQueueInfo() == QUEUE_EXECUTION_FINISHED)
		{
			this->turn_status = TURN_ENDED;
			this->turn_count += 1;

			if (getTurnType() == TURN_PLAYER)
				ui.onPlayerTurnStart();

			this->enemies["Amon"]->animComp->addToQueue("SLIME_IDLE", false, LOOP, -1);
			this->players["The One"]->animComp->addToQueue("THE_ONE_IDLE", false, LOOP, -1);
		}
	}
}

void BattleState::update(const float& dt)
{
	this->updateMousePositions();
	//this->updateKeytime(dt);
	this->updateInput(dt);

	if (!this->paused) {
		this->updateGui();
		this->updateTurns();
		//this->updateEditorInput(dt);

		for (auto player : players)
		{
			player.second->update(dt);
		}

		for (auto enemy :enemies)
		{
			enemy.second->update(dt);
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
}

void BattleState::render(sf::RenderTarget* target)
{
	if (!target)
		target = this->stateData->renderTexture;

	target->setView(*this->stateView);

	for (auto enemy : this->enemies)
		enemy.second->render(*target);

	for (auto player : this->players)
		player.second->render(*target);

	this->renderGui(*target);

	if (this->paused) {
		this->pmenu->render(*target);
	}
}
