#pragma once

#include "Stickfigure.h"

class Chunker {
private:
	//std::map<int, std::map<int, std::shared_ptr<Chunk>>> chunks;
	
	// int - chunkKey
	// int - pos of figure in og vector
	// shared_ptr stickfigure - figure
	static std::vector<std::tuple<int, int, std::shared_ptr<Stickfigure>>> spatialLookup;
	static std::vector<int> startIndices;

	static std::shared_ptr<HitboxComp> hitboxComp;
public:
	static void init(std::vector<std::shared_ptr<Stickfigure>>& gameEntities);
	static void cleanup();

	static inline sf::Vector2i PositionToChunkCoord(sf::Vector2f position, uint32_t gridSize);
	static inline uint32_t HashChunk(int chunkX, int chunkY);
	static inline uint32_t GetKeyFromHash(uint32_t hash);
	
	static std::vector<std::shared_ptr<Stickfigure>>& getEntitiesInChunk(sf::Vector2f pos);
	static void getEntitiesInChunk(sf::Vector2f pos, std::vector<std::shared_ptr<Stickfigure>>& entityVec);
	static int getClosestStickfigureInChunk(sf::Vector2f pos, uint64_t id);
	static int getClosestStickfigureInSurroundingChunks(sf::Vector2f pos, uint64_t id);

	//void addToChunk(std::shared_ptr<Stickfigure> entity);
	static void update(std::vector<std::shared_ptr<Stickfigure>>& gameEntities);
	static void render(sf::RenderTarget* target);
};