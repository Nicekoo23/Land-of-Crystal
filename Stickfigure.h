#pragma once

#include "Entity.h"

class Stickfigure :
    public Entity
{
	friend class EntityManager;
	friend class GameState;
	friend class BattleState;
private:
	void initVariables();
protected:

	void initStats();
public:
	Stickfigure() = delete;
	Stickfigure(const sf::Texture& texture);
	Stickfigure(const sf::Texture& texture, const float x_pos, const float y_pos);
	virtual ~Stickfigure();

	static xorshiftr128plus_state seed;

	//component funcs
	void setTexture(sf::Texture& texture);
	void createHitboxComponent(
		const float offset_x, const float offset_y,
		const float width, const float height
	);
	void createMovementComponent(const float maxVelocity, const float accln, const float deccln);
	void createAnimationComponent(sf::Texture& texture_sheet);

	virtual void setPosition(const float x, const float y);

	virtual void move(const float dir_x, const float dir_y, const float& dt);
	virtual inline void update(const float& dt);
	virtual void render(sf::RenderTarget& target);
};

