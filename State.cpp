#include "stdafx.h"
#include "State.h"

State::State(StateData* state_data) {
	this->stateData = state_data;
	//this->window = state_data->window;
	//this->supportedKeys = state_data->supportedKeys;
	//this->states = state_data->states;
	this->quit = false;
	this->paused = false;
	//this->keyTime = 0.f;
	//this->keyTimeMax = 10.f;
	this->gridSize = state_data->gridSize;
}

State::~State() {

}

const bool& State::getQuit() const
{
	return this->quit;
}

/*const bool State::getKeyTime() {
	if (this->keyTime >= this->keyTimeMax) {
		this->keyTime = 0.f;
		return true;
	}

	return false;
}*/

void State::endState() {
	this->quit = true;
}

void State::pauseState()
{
	this->paused = true;
}

void State::unpauseState()
{
	this->paused = false;
}

void State::updateMousePositions(sf::View* view) {
	//std::cout << "RATIO WIDTH : " << ((float) this->stateData->gfxSettings->resolution.size.x / 1920) << "\n";
	//std::cout << "RATIO HEIGHT : " << ((float) this->stateData->gfxSettings->resolution.size.y / 1080) << "\n";

	float ratioW = sf::Mouse::getPosition(*this->stateData->window).x / ((float)this->stateData->gfxSettings->resolution.size.x / this->stateData->gfxSettings->baseResolution.size.x);
	float ratioH = sf::Mouse::getPosition(*this->stateData->window).y / ((float)this->stateData->gfxSettings->resolution.size.y / this->stateData->gfxSettings->baseResolution.size.y);

	//this->stateData->renderTexture->setView(*view);

	this->mousePosScreen = sf::Mouse::getPosition();
	this->mousePosWindow = sf::Vector2i((int)ratioW, (int)ratioH);
	this->mousePosView = this->stateData->rendTexGUI->mapPixelToCoords(this->mousePosWindow);
	this->mousePosGrid = 
		sf::Vector2i(
			this->mousePosView.x / this->gridSize,
			this->mousePosView.y / this->gridSize
		);

	this->stateData->renderTexture->setView(this->stateData->renderTexture->getDefaultView());
}

/*void State::updateKeytime(const float& dt) {
	if (this->keyTime < this->keyTimeMax)
		this->keyTime += 100.f * dt;
}*/
