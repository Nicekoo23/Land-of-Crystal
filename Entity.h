#pragma once

#include "HitboxComp.h"
#include "MoveComp.h"
#include "AnimComp.h"
#include "Modifiers.h"

class Entity
{
	friend class EntityManager;
	friend class Chunker;
	friend class PlayerComp;
private:

	void initVariables();
protected:
	long id;

	sf::Sprite sprite;

	std::shared_ptr<HitboxComp> hitboxComp;
	std::shared_ptr<MoveComp> moveComp;
	std::shared_ptr<AnimComp> animComp;

	static xorshiftr128plus_state entityID_seed;
public:
	// constructor/destructors

	// no default constructor allowed
	Entity() = delete;
	Entity(const sf::Texture& texture);
	Entity(const sf::Texture& texture, const float x_pos, const float y_pos);
	virtual ~Entity();

	/*static bool comp(const std::pair<int, std::shared_ptr<Entity>>& A,
		const std::pair<int, std::shared_ptr<Entity>>& B
	) {
		return A.first < B.first;
	};*/

	// getters
	[[nodiscard]] inline const long getId() const { return this->id; }
	[[nodiscard]] inline const sf::Vector2f getPosition() const { return this->sprite.getPosition(); }
	[[nodiscard]] inline const sf::Texture& getTexture() const { return this->sprite.getTexture(); }

	// component funcs
	void setTexture(sf::Texture& texture);
	void createHitboxComponent(
		const float offset_x, const float offset_y, 
		const float width, const float height
	);
	void createMovementComponent(const float maxVelocity, const float accln, const float deccln);
	void createAnimationComponent(sf::Texture& texture_sheet);

	// modifiers
	virtual void setPosition(const float x, const float y);
	virtual void move(const float dir_x, const float dir_y, const float& dt);

	// updaters
	virtual void update(const float& dt);

	// render functions
	virtual void render(sf::RenderTarget& target);
};

