#pragma once

enum MoveState {
	IDLE = 0,
	MOVING_LEFT,
	MOVING_RIGHT,
	MOVING_FRONT,
	MOVING_BACK,
	MOVING_FRONT_LEFT,
	MOVING_FRONT_RIGHT,
	MOVING_BACK_LEFT,
	MOVING_BACK_RIGHT = 8,
	INVALID_MOVEMENT,
};

struct MoveComp
{
	friend class Player;
private:
	sf::Sprite& sprite;

	float maxVel;
	float accln;
	float deccln;

	sf::Vector2f vel;

	//init funcs

public:
	MoveComp(sf::Sprite& sprite, float maxVel, float accln, float dccln);
	virtual ~MoveComp();

	//accessors
	const float& getMaxVelocity() const;
	const sf::Vector2f& getVelocity() const;

	//funcs
	const MoveState moving() const;

	void move(const float dir_x, const float dir_y, const float& dt);
	void update(const float& dt);
};

