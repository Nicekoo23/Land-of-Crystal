#pragma once
#include "Tile.h"

class TileMap {
private:
	sf::Vector2u chunkPos;

	float gridSizeF;
	unsigned gridSizeU;
	sf::Vector2u maxSize;
	unsigned layers;
	std::vector<std::vector<std::vector<Tile*>>> map;

	sf::Texture tileSheet;

public:
	TileMap(float gridSize, unsigned width, unsigned height);
	virtual ~TileMap();

	//Accessors
	const sf::Texture* getTileSheet() const;

	void saveToFile(const std::string path);
	void loadFromFile(const std::string path);

	void addTile(const unsigned x, const unsigned y, const unsigned z, const sf::IntRect& texture_rect);
	void addTile(const unsigned x, const unsigned y, const unsigned z, float width, float height, sf::Texture& text, const sf::IntRect& texture_rect);
	void removeTile(const unsigned x, const unsigned y, const unsigned z);

	void update(sf::Texture& texture);
	void render(sf::RenderTarget& target);
};
