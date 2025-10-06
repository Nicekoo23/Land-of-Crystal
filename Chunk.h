#pragma once

#include "HitboxComp.h"

class Entity;

struct Chunk {
	friend class Chunker;
private:
	sf::Vector2f chunkPos;
	sf::Vector2f maxSize;

	std::vector<std::weak_ptr<Entity>> entities;

	std::shared_ptr<HitboxComp> hitboxComp;

public:
	Chunk(sf::Vector2f chunkPos, float gridSize);
	~Chunk();

	inline const sf::Vector2f getPosition() { return chunkPos; }

	//void addEntity(std::shared_ptr<Entity> entity);
	//void removeEntity(long id);

	static bool isWithinChunk(float xpos, float ypos);

	void update(const float& dt);
	void render(sf::RenderTarget* target);
};

