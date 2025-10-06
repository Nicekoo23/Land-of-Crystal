#include "stdafx.h"
#include "GraphicsSettings.h"

GraphicsSettings::GraphicsSettings() {
	this->title = "THE ORION!!";
	this->resolution = sf::VideoMode::getDesktopMode();
	this->fullscreen = false;
	this->verticalSync = false;
	this->frameRateLimit = 120;
	this->videoModes = sf::VideoMode::getFullscreenModes();
}

void GraphicsSettings::saveToFile(const std::string path) {
	std::ofstream ofs(path);

	if (ofs.is_open()) {
		ofs << title;
		ofs << this->resolution.size.x << " " << this->resolution.size.y;
		ofs << this->fullscreen;
		ofs << this->frameRateLimit;
		ofs << this->verticalSync;
		ofs << this->contextSettings.antiAliasingLevel;
	}

	ofs.close();
};

void GraphicsSettings::loadFromFile(std::string path) {
	std::ifstream ifs(path);

	if (ifs.is_open()) {
		std::getline(ifs, title);
		ifs >> this->resolution.size.x >> this->resolution.size.y;
		ifs >> this->fullscreen;
		ifs >> this->frameRateLimit;
		ifs >> this->verticalSync;
		ifs >> this->contextSettings.antiAliasingLevel;
	}

	std::cout << this->contextSettings.antiAliasingLevel << "\n";

	ifs.close();
};