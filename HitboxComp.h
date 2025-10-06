#pragma once

struct HitboxComp {
private:
	sf::Sprite& sprite;
	sf::RectangleShape hitbox;

	float offsetX;
	float offsetY;

public:
	HitboxComp(sf::Sprite& sprite, float offset_x, float offset_y, float width, float height);
	HitboxComp(float xpos, float ypos, float width, float height);
	virtual ~HitboxComp();

	//funcs
	bool checkIntersect(const sf::FloatRect& frect);

	void update();
	void update(float xpos, float ypos);
	void render(sf::RenderTarget& target);
};