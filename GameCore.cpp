#include "stdafx.h"
#include "GameCore.h"

// Initializer Functions
void GameCore::initVariables() {
    this->window = NULL;
    this->dt = 0.f;
    this->gridSize = 32.f;
    this->paused = false;

    ResourceRegistry::loadTextureAtlas("Resources/Images/Icons/menu_tilemap_small.atl", "MENU_TILE_MAP", { 8,8 });
}

void GameCore::initGraphicsSettings() {
    this->gfxSettings.loadFromFile("Config/graphics.ini");
    this->gfxSettings.baseResolution = sf::VideoMode({ 1920, 1080 });
}

void GameCore::initWindow() {
    /* Creates a Window */

    //this->window = new sf::RenderWindow();

    if (this->gfxSettings.fullscreen)
        this->window = new sf::RenderWindow(
            this->gfxSettings.resolution,
            this->gfxSettings.title,
            sf::Style::Titlebar,
            sf::State::Fullscreen,
            this->gfxSettings.contextSettings
        );
    else
        this->window = new sf::RenderWindow(
            this->gfxSettings.resolution,
            this->gfxSettings.title,
            sf::Style::Titlebar | sf::Style::Close,
            sf::State::Windowed,
            this->gfxSettings.contextSettings
        );

    this->window->setFramerateLimit(this->gfxSettings.frameRateLimit);
    this->window->setVerticalSyncEnabled(this->gfxSettings.verticalSync);

    this->renderTexture = new sf::RenderTexture({1920, 1080});
    this->view = new sf::View(sf::FloatRect({ 0.f, 0.f }, { 1920.f, 1080.f }));
    this->rendTexGUI = new sf::RenderTexture({ 1920, 1080 });

    //this->view->setSize({ 1920.f, -1080.f });

    this->renderTexture->setView(*view);
    //this->rendTexGUI->setView(*view);
}

void GameCore::initKeys() {
    std::ifstream ifs("Config/supported_keys.ini");

    if (ifs.is_open()) {
        std::string key = "";
        int key_value = 0;
        while (ifs >> key >> key_value)
            this->supportedKeys[key] = key_value;
    }

    ifs.close();

    InputManager::init();
}

void GameCore::initStateData() {
    this->stateData.window = this->window;
    this->stateData.renderTexture = this->renderTexture;
    this->stateData.rendTexGUI = this->rendTexGUI;
    this->stateData.view = this->view;

    this->stateData.gfxSettings = &this->gfxSettings;
    this->stateData.supportedKeys = &this->supportedKeys;
    this->stateData.states = &this->states;
    this->stateData.gridSize = this->gridSize;
}

void GameCore::initStates() {
    std::cout << "STARTSTATE " << this->stateData.states->size() << "\n";
    this->states.push(new MainMenuState(&this->stateData));
    std::cout << "STARTSTATE_2 " << this->stateData.states->size() << "\n";
}

// Constructor/Destructor
GameCore::GameCore() {
    this->initVariables();
    this->initGraphicsSettings();
    this->initKeys();
    this->initWindow();
    this->initStateData();
    this->initStates();
}

GameCore::~GameCore() {
	//delete this->window;
    while (!this->states.empty()) {
        //delete this->states.top();
        this->states.pop();
    }
}

void GameCore::endApplication() {
    std::cout << "ENDING APPLICATION, STACK SIZE: " << this->stateData.states->size() << std::endl;
    std::cout << "Ending Application" << "\n";
}


// Functions
void GameCore::updateDt() {
    this->dt = this->dtClock.restart().asSeconds();
}

void GameCore::updateSFMLEvents() {
    while (InputManager::sfEvent = this->window->pollEvent())
    {
        if (InputManager::sfEvent->is<sf::Event::Closed>())
            this->window->close();

        if (InputManager::sfEvent->is<sf::Event::FocusLost>())
            this->paused = true;
        else if (InputManager::sfEvent->is<sf::Event::FocusGained>())
            this->paused = false;
    }

    InputManager::updateInputs();
}

void GameCore::update() {
    this->updateSFMLEvents();

    if (!this->states.empty()) {
        if (!this->paused) {
            this->states.top()->update(this->dt);
            if (this->states.top()->getQuit()) {

                this->states.top()->endState();
                //delete this->states.top();
                this->states.pop();
            }
        }
    }
    // Application end
    else {
        this->endApplication();
        this->window->close();
    }
}

void GameCore::render() {
    this->stateData.renderTexture->clear(sf::Color(0, 0, 0, 0));
    this->stateData.rendTexGUI->clear(sf::Color(0, 0, 0, 0));
    this->window->clear();

    //this->renderTexture->setView(*view);

    // render stuff
    if (!this->states.empty())
        this->states.top()->render(this->renderTexture);

    this->stateData.renderTexture->display();
    this->stateData.rendTexGUI->display();

    sf::Sprite s1(this->stateData.renderTexture->getTexture());
    //sprite.setOrigin({ 0.f, (float) this->gfxSettings.resolution.size.y });
    s1.setScale({(float)this->gfxSettings.resolution.size.x / (float)gfxSettings.baseResolution.size.x,
        (float)this->gfxSettings.resolution.size.y / (float)gfxSettings.baseResolution.size.y}
    );

    sf::Sprite s2(this->stateData.rendTexGUI->getTexture());
    s2.setScale({ (float)this->gfxSettings.resolution.size.x / (float)gfxSettings.baseResolution.size.x,
        (float)this->gfxSettings.resolution.size.y / (float)gfxSettings.baseResolution.size.y }
    );

    this->window->draw(s1);
    this->window->draw(s2);
    
    this->window->display();
}

void GameCore::run() {
    while (this->window->isOpen())
    {
        this->updateDt();
        this->update();

        //if (!this->paused)
        this->render();
    }
}


/*
* Extinct code from the very start of development lol
 //////////////////////////////////////////////////////////////////////////////////////////////////////////////////

 if (this->window->hasFocus() == true) {
     if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
     {
         sprP.x += 0.2f;
     }
     else if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
     {
         sprP.x += -0.2f;
     }
     else if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
     {
         sprP.y += -0.2f;
     }
     else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
     {
         sprP.y += 0.2f;
     }
 }

 sprite.setPosition(sf::Vector2f(floor(sprP.x - ((int)sprP.x % 8)), floor(sprP.y - ((int)sprP.y % 8))));
 std::cout << sprite.getPosition().x << std::endl;

 //////////////////////////////////////////////////////////////////////////////////////////////////////////////////
 */


