#pragma once

class GraphicsSettings {
public:
	std::string title;
	sf::VideoMode resolution;
	sf::VideoMode baseResolution;

	bool fullscreen;
	bool verticalSync;
	unsigned frameRateLimit;

	sf::ContextSettings contextSettings;
	std::vector<sf::VideoMode> videoModes;

	GraphicsSettings();
	virtual ~GraphicsSettings() {};

	void saveToFile(const std::string path);
	void loadFromFile(std::string path);
};

