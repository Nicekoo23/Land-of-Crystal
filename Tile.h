#pragma once

enum TileID {
	GRASS_FULL = 0,
	GRASS_HALF_LEFT,
	GRASS_HALF_RIGHT,
	GRASS_HALF_TOP,
	GRASS_HALF_BOTTOM,
	GRASS_FOURTH_TOP_LEFT,
	GRASS_FOURTH_TOP_RIGHT,
	DIRT = 1,
	WATER = 2,
	SAND = 3,
	ROCK = 4,
};

class Tile {
private:

protected:
	sf::Texture& text;
	sf::RenderTexture rendText;
	std::deque<sf::IntRect> textRects;

	sf::RectangleShape shape;
	unsigned short ID;
public:
	//Tile();
	Tile(float x, float y, float gridSizeF, sf::Texture& texture, const sf::IntRect& texture_rect);
	Tile(float x, float y, float width, float height, sf::Texture& texture, const sf::IntRect& texture_rect);
	virtual ~Tile();

	const sf::IntRect getTopIntRect();

	void addTexRect(const sf::IntRect& textRect);
	void removeTopTexRect();

	bool isSubLayerEmpty() const;

	void update();
	void render(sf::RenderTarget& target);
};
