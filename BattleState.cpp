#include "stdafx.h"
#include "BattleState.h"

void BattleState::initVariables() {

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

	if (!this->textures["MENU_TILE_MAP"].loadFromFile("Resources/Images/Icons/menu_tilemap_small.png"))
		throw "ERROR::GAME_STATE::FAILED TO LOAD MENU_TILE_MAP TEXTURE";

	if (!this->textures["THE_ONE"].loadFromFile("Resources/Images/Sprites/the_one_white.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD ATTACK_ICON TEXTURE";

	if (!this->textures["BLUE_SLIME"].loadFromFile("Resources/Images/Sprites/slime_sprite.png"))
		throw "ERROR::MAIN_MENU_STATE::FAILED TO LOAD ATTACK_ICON TEXTURE";
}

void BattleState::initPauseMenu()
{
	this->pmenu = new PauseMenu(this->stateData->gfxSettings->baseResolution, this->font, 8, this->textures["MENU_TILE_MAP"], *this->stateData->renderTexture);
	this->pmenu->addButton("QUIT", 900.f, "Quit");
}

void BattleState::initGui()
{
	gui_manager.addFrame(
		{ "MENU_FRAME",
		{100, 800}, 1,
		{1600, 200}},
		8,
		this->textures["MENU_TILE_MAP"]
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
		{ 250, 650 }, 1, { 128, 128 }},
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		{ 64, 64 },
		this->textures["ITEM_ICON"]
	);

	// initialize magic button
	gui_manager.addImageButton(
		{ "MAGIC_BUTTON",
		{ 400, 650 }, 2, { 128, 128 }},
		sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255), sf::Color(255, 255, 255, 255),
		{ 64, 64 },
		this->textures["MAGIC_ICON"]
	);

	auto func = std::bind(&gui::UIObject::updateFromTween, gui_manager.imageButtons["MAGIC_BUTTON"], 
		std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5);

	gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->createTransformBatch(
		func,
		gui_manager.imageButtons["MAGIC_BUTTON"]->getInternalId(),
		1,
		{
			{400, 650}, {1,1}, sf::Color::White,
			{800, 650}, {1,1}, sf::Color::Blue
		},
		100.f,
		EASING_LINEAR_IN_OUT,
		PLAY_ONCE
	);

	gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->createTransformBatch(
		func,
		gui_manager.imageButtons["MAGIC_BUTTON"]->getInternalId(),
		1,
		{
			{800, 650}, {1,1}, sf::Color::Blue,
			{400, 650}, {1,1}, sf::Color::White
		},
		100.f,
		EASING_LINEAR_IN_OUT,
		PLAY_ONCE
	);

	auto fn = [&]() {
		std::shared_ptr<AnimationCommand> command = std::shared_ptr<AnimationCommand>(
			new AnimationCommand(
				true,
				"The One",
				"Amon",
				"THE_ONE_ATTACK"
			)
			);

		action_queue->pushIntoQueue(command);

		std::cout << "ANIMATION ADDED" << "\n";

		std::shared_ptr<DelayCommand> delay = std::shared_ptr<DelayCommand>(
			new DelayCommand(
				true,
				"The One",
				"Amon",
				100.f
			)
			);

		action_queue->pushIntoQueue(delay);
	};

	this->gui_manager.imageButtons["MAGIC_BUTTON"]->subscribeToPressEvent(fn);
}

void BattleState::addPlayers()
{
	float y = 100.f;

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

		y += 200.f;

		this->players[player.first]->animComp->addAnimation("THE_ONE_ATTACK", 12.f, 16, 0, 26, 0, 160, 160);
		this->players[player.first]->animComp->addAnimation("THE_ONE_IDLE", 12.f, 0, 0, 9, 0, 160, 160);
		this->players[player.first]->animComp->addAnimation("THE_ONE_HURT", 12.f, 0, 1, 8, 1, 160, 160);

		this->players[player.first]->animComp->addToQueue("THE_ONE_IDLE", false, LOOP, -1);
	}
}

void BattleState::addEnemies(sf::Texture& enemyTexture)
{
	this->enemies["Amon"] = std::shared_ptr<BattleEntity>(
		new BattleEntity(
			0,
			{1500.f, 200.f},
			nullptr,
			enemyTexture,
			{160.f, 160.f}
		)
	);


	this->enemies["Amon"]->animComp->addAnimation("SLIME_IDLE", 12.f, 0, 0, 6, 0, 160, 160);
	this->enemies["Amon"]->animComp->addAnimation("SLIME_ATTACK", 12.f, 7, 0, 14, 0, 160, 160);

	this->enemies["Amon"]->animComp->addToQueue("SLIME_IDLE", false, LOOP, -1);
}

void BattleState::initActionQueue()
{
	this->action_queue = std::shared_ptr<ActionQueue>( new ActionQueue() );
}

void BattleState::initTurn()
{
	this->first_turn = TURN_PLAYER;
	this->second_turn = TURN_ENEMY;

	this->turn_count += 1;


}

BattleState::BattleState(StateData* stateData, sf::Font& font)
	: State(stateData), cursorText(font), gui_manager(*stateData->renderTexture) {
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
	this->addEnemies(this->textures["BLUE_SLIME"]);
	this->addPlayers();

	this->gui_manager.addTextLabel(
		{ "DEBUG_PLAYER_1",
		{500, 100}, 1,
		{1, 1}},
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

	gui_manager.update(this->mousePosView, 0.f);

	if (this->turn_status != TURN_STARTED && this->getTurnType() == TURN_PLAYER)
	{
		if (InputManager::returnKeyAction(sf::Keyboard::Key::Z) == INPUT_PRESSED)
		{
			std::cout << "TURN STARTED" << "\n";
			this->turn_status = TURN_STARTED;
		}
	}
	else if (this->turn_status != TURN_STARTED && this->getTurnType() == TURN_ENEMY)
	{
		for (int i = 0; i != 6; i++)
		{
			std::shared_ptr<DelayCommand> delay = std::shared_ptr<DelayCommand>(
				new DelayCommand(
					true,
					"Amon",
					"The One",
					1.f
				)
				);

			action_queue->pushIntoQueue(delay);

			std::shared_ptr<AnimationCommand> command = std::shared_ptr<AnimationCommand>(
				new AnimationCommand(
					true,
					"Amon",
					"The One",
					"SLIME_ATTACK"
				)
				);

			action_queue->pushIntoQueue(command);

			std::shared_ptr<AttackCommand> attack = std::shared_ptr<AttackCommand>(
				new AttackCommand(
					false,
					"Amon",
					"The One",
					5.f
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

			action_queue->pushIntoQueue(attack);
			action_queue->pushIntoQueue(command2);
		}

		this->turn_status = TURN_STARTED;
	}

	std::stringstream ss;

	ss << "NAME : " << "The One\n" << "HEALTH : " << this->players["The One"]->getModifierComp()->phenotypes[ptm_k::HEALTH] << " / " << this->players["The One"]->getModifierComp()->phenotypes[ptm_k::MAX_HEALTH];

	this->gui_manager.textLabels["DEBUG_PLAYER_1"]->setString(ss.str());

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

	if (this->gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->isQueuePlayed() == true)
	{
		auto func = std::bind(&gui::UIObject::updateFromTween, gui_manager.imageButtons["MAGIC_BUTTON"],
			std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5);

		gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->createTransformBatch(
			func,
			gui_manager.imageButtons["MAGIC_BUTTON"]->getInternalId(),
			1,
			{
				{400, 650}, {1,1}, sf::Color::White,
				{800, 650}, {1,1}, sf::Color::Blue
			},
			100.f,
			EASING_LINEAR_IN_OUT,
			PLAY_ONCE
		);

		gui_manager.imageButtons["MAGIC_BUTTON"]->tweenComp->createTransformBatch(
			func,
			gui_manager.imageButtons["MAGIC_BUTTON"]->getInternalId(),
			1,
			{
				{800, 650}, {1,1}, sf::Color::Blue,
				{400, 650}, {1,1}, sf::Color::White
			},
			100.f,
			EASING_LINEAR_IN_OUT,
			PLAY_ONCE
		);
	}

	if (InputManager::returnKeyAction(sf::Keyboard::Key::K) == INPUT_PRESSED)
	{
		this->gui_manager.removeFrame("MENU_FRAME");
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

		this->action_queue->executeQueue(func);

		if (this->action_queue->getQueueInfo() == QUEUE_EXECUTION_FINISHED)
		{
			this->turn_status = TURN_ENDED;
			this->turn_count += 1;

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
			player.second->animComp->playQueue(dt);
		}

		for (auto enemy :enemies)
		{
			enemy.second->animComp->playQueue(dt);
		}

	}
	else {
		this->pmenu->update(this->mousePosView);
		this->updatePauseMenuButtons(dt);
	}
}

void BattleState::renderGui(sf::RenderTarget& target)
{
	gui_manager.render(target);
}

void BattleState::render(sf::RenderTarget* target)
{
	if (!target)
		target = this->stateData->window;

	for (auto enemy : this->enemies)
		enemy.second->render(*target);

	for (auto player : this->players)
		player.second->render(*target);

	this->renderGui(*target);

	if (this->paused) {
		this->pmenu->render(*target);
	}
}



ActionCommand::~ActionCommand()
{

}

ActionCommand::ActionCommand(bool haltQueue, std::string casterName, std::string targetName)
{
	this->execution_info = COMMAND_EXECUTE_UNSTARTED;

	this->casterName = casterName;
	this->targetName = targetName;

	this->haltQueue = haltQueue;
}


DelayCommand::DelayCommand(bool haltQueue, std::string casterName, std::string targetName, float delay_amount) : ActionCommand(haltQueue, casterName, targetName)
{
	this->clockComp = ClockComp();
	this->delayAmount = delay_amount;
}

void DelayCommand::startExecution(std::shared_ptr<BattleEntity> caster, std::shared_ptr<BattleEntity> target)
{
	if (this->execution_info == COMMAND_EXECUTE_UNSTARTED)
	{
		this->clockComp.takeTimeStamp();
		this->execution_info = COMMAND_EXECUTE_STARTED;
	}

	if (this->clockComp.getElapsedTimeSinceStamp() >= this->delayAmount)
	{
		this->execution_info = COMMAND_EXECUTE_FINISHED;
	}
}

AnimationCommand::AnimationCommand(bool haltQueue, std::string casterName, std::string targetName, std::string animName) : ActionCommand(haltQueue, casterName, targetName)
{
	this->animQueueId = 0;
	this->animName = animName;
}

void AnimationCommand::startExecution(std::shared_ptr<BattleEntity> caster, std::shared_ptr<BattleEntity> target)
{
	//std::cout << "EXECUTION INFO : " << this->execution_info << "\n";
	//std::cout << "ANIM ID : " << this->animQueueId << "\n";

	if (this->execution_info == COMMAND_EXECUTE_UNSTARTED)
	{
		caster->animComp->clearQueue();

		std::cout << "ADDING" << "\n";
		this->animQueueId = caster->animComp->addToQueue(this->animName, true, PLAY_ONCE);

		this->execution_info = COMMAND_EXECUTE_STARTED;
	}

	//std::cout << caster->animComp->isDone(this->animQueueId) << " : DONE STATUS" << "\n";
	
	// If command is meant to halt/delay the queue until it finishes, it checks if the animation has finished playing before ending execution
	// else it finishes execution without waiting for animation to finish playing
	if (this->haltQueue == true)
	{
		if (caster->animComp->isDone(this->animQueueId) == true)
		{
			std::cout << "DONE!!\n";
			this->execution_info = COMMAND_EXECUTE_FINISHED;
		}
	}
	else
	{
		this->execution_info = COMMAND_EXECUTE_FINISHED;
	}
}

AttackCommand::AttackCommand(bool haltQueue, std::string casterName, std::string targetName, float rawDamage) : ActionCommand(haltQueue, casterName, targetName)
{
	this->damage = rawDamage;
}

void AttackCommand::startExecution(std::shared_ptr<BattleEntity> caster, std::shared_ptr<BattleEntity> target)
{
	this->execution_info = COMMAND_EXECUTE_STARTED;

	//std::cout << "DAMAGE EXECUTION : " << this->damage << "\n";
	target->takeDamage(this->damage);

	this->execution_info = COMMAND_EXECUTE_FINISHED;
}


ActionQueue::ActionQueue()
{

}

ActionQueue::~ActionQueue()
{
	this->clearQueue();
}

void ActionQueue::pushIntoQueue(std::shared_ptr<ActionCommand> command)
{
	this->commands.push_back(command);
}

void ActionQueue::executeQueue(std::function<std::shared_ptr<BattleEntity>(std::string name)> getBattleEntity)
{
	//std::cout << "EMPTY : " << this->commands.size() << "\n";

	// Check if Queue is empty
	if (this->commands.empty() == true)
	{
		this->queueInfo = QUEUE_EXECUTION_FINISHED;

		// nothing to execute
		return;
	}
	else
	{
		this->queueInfo = QUEUE_EXECUTION_STARTED;
	}

	//std::cout << "EXECUTION INFO : " << this->commands.front()->getExecutionInfo() << "\n";

	// Check status of Command
	if (this->commands.front()->getExecutionInfo() == COMMAND_EXECUTE_UNSTARTED)
	{
		// Command not executed, execute command

		if (getBattleEntity(this->commands.front()->getCasterName()) != nullptr &&
			getBattleEntity(this->commands.front()->getTargetName()) != nullptr)
		{
			// caster and target exist, start execution of command
			this->commands.front()->startExecution(
				getBattleEntity(this->commands.front()->getCasterName()),
				getBattleEntity(this->commands.front()->getTargetName())
			);
		}
		else
		{
			// either caster or target doesn't exist, remove this command

			std::cout << "something does't exist" << "\n";

			this->commands.front().reset();
			this->commands.pop_front();
		}
	}
	else if (this->commands.front()->getExecutionInfo() == COMMAND_EXECUTE_STARTED)
	{
		// execution has started, call run method 
		this->commands.front()->startExecution(
			getBattleEntity(this->commands.front()->getCasterName()),
			getBattleEntity(this->commands.front()->getTargetName())
		);
	}
	
	if (this->commands.front()->getExecutionInfo() == COMMAND_EXECUTE_FINISHED)
	{
		//std::cout << "FINISHED" << "\n";
		// Command has finished execution, remove command and proceed to next command
		this->commands.front().reset();
		this->commands.pop_front();
	}

	// check if queue is empty, if empty, Queue Execution has finished
	if (this->commands.empty() == true)
	{
		std::cout << "execution ends" << "\n";
		this->queueInfo = QUEUE_EXECUTION_FINISHED;
	}
}

void ActionQueue::clearQueue()
{
	for (auto command : this->commands)
	{
		command.reset();
	}

	this->commands.clear();
}
