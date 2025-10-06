#include "stdafx.h"
#include "Chunker.h"

std::vector<std::tuple<int, int, std::shared_ptr<Stickfigure>>> Chunker::spatialLookup;
std::vector<int> Chunker::startIndices;

std::shared_ptr<HitboxComp> Chunker::hitboxComp;

void Chunker::init(std::vector<std::shared_ptr<Stickfigure>>& gameEntities) {
    update(gameEntities);

    hitboxComp = std::shared_ptr<HitboxComp>(new HitboxComp(
        0.f, 0.f,
        GRID_SIZE, GRID_SIZE
    ));
}

void Chunker::cleanup() {
    for (auto& itr : spatialLookup) {
        std::get<2>(itr).reset();
    }

    hitboxComp.reset();
}

inline sf::Vector2i Chunker::PositionToChunkCoord(sf::Vector2f position, uint32_t gridSize)
{
    int chunkX = (int)(position.x / gridSize);
    int chunkY = (int)(position.y / gridSize);

    return { chunkX, chunkY };
}

inline uint32_t Chunker::HashChunk(int chunkX, int chunkY)
{
    return ((uint32_t)chunkX * 15823) + ((uint32_t)chunkY * 9737333);
}

inline uint32_t Chunker::GetKeyFromHash(uint32_t hash)
{
    return hash % (uint32_t)spatialLookup.size();
}

/*
void Chunker::addToChunk(std::shared_ptr<Stickfigure> entity) {
    int x = entity->getPosition().x - ((int)entity->getPosition().x % 100);
    int y = entity->getPosition().y - ((int)entity->getPosition().y % 100);

    if (chunks.count(x) == 1) {
        if (chunks[x].count(y) == 1) {
            entity->chunk = chunks[x][y];
        }
    }
}*/

void Chunker::getEntitiesInChunk(sf::Vector2f pos, std::vector<std::shared_ptr<Stickfigure>>& entityVec) {
    auto chunkPos = Chunker::PositionToChunkCoord(pos, GRID_SIZE);
    uint32_t chunkKey = Chunker::GetKeyFromHash(Chunker::HashChunk(chunkPos.x, chunkPos.y));

    auto& start = spatialLookup[startIndices[chunkKey]];

    for (int i = std::get<0>(start); i < spatialLookup.size(); ++i) {
        auto& entityPair = spatialLookup[i];

        if (std::get<0>(entityPair) == chunkKey && std::get<0>(entityPair) != INT_MAX)
            entityVec.push_back(std::get<2>(entityPair));
    }
}

std::vector<std::shared_ptr<Stickfigure>>& Chunker::getEntitiesInChunk(sf::Vector2f pos) {
    std::vector<std::shared_ptr<Stickfigure>> entities;

    getEntitiesInChunk(pos, entities);

    return entities;
}

int Chunker::getClosestStickfigureInChunk(sf::Vector2f pos, uint64_t id)
{
    int closest = INT_MAX;
    float dist = INT_MAX;

    auto chunkPos = Chunker::PositionToChunkCoord(pos, GRID_SIZE);
    uint32_t chunkKey = Chunker::GetKeyFromHash(Chunker::HashChunk(chunkPos.x, chunkPos.y));

    //std::cout << startIndices[chunkKey] << "\n";
    if (startIndices[chunkKey] == NULL || startIndices[chunkKey] == INT_MAX) { return 56634; };

    auto& start = spatialLookup[startIndices[chunkKey]];

    for (int i = std::get<0>(start); i < spatialLookup.size(); ++i) {
        auto& entityPair = spatialLookup[i];

        //std::cout << (std::get<0>(entityPair) != INT_MAX ? std::get<2>(entityPair)->getId() : INT_MAX);

        if (std::get<0>(entityPair) == chunkKey && std::get<0>(entityPair) != INT_MAX) {

            //std::cout << entityPair.second->getId() << "\n";
            //std::cout << id << " ID \n";

            if (id != NULL && std::get<2>(entityPair)->getId() == id) { continue; }

            float t_dist = (std::get<2>(entityPair)->getPosition() - pos).lengthSquared();

            if (t_dist < dist) {
                dist = t_dist;
                closest = std::get<1>(entityPair);
                //std::cout << "Stickfigure found\n";
            }
        }
    }

    return closest;
}

int Chunker::getClosestStickfigureInSurroundingChunks(sf::Vector2f pos, uint64_t id) {
    sf::Vector2f positions[9] = {
        pos,
        pos + sf::Vector2f(0, GRID_SIZE),
        pos + sf::Vector2f(0, -GRID_SIZE),
        pos + sf::Vector2f(GRID_SIZE, 0),
        pos + sf::Vector2f(-GRID_SIZE, 0),
        pos + sf::Vector2f(GRID_SIZE, GRID_SIZE),
        pos + sf::Vector2f(GRID_SIZE, -GRID_SIZE),
        pos + sf::Vector2f(-GRID_SIZE, GRID_SIZE),
        pos + sf::Vector2f(-GRID_SIZE, -GRID_SIZE)
    };

    std::vector<std::shared_ptr<Stickfigure>> entities;

    int closest = INT_MAX;
    float dist = INT_MAX;

    for (auto& position : positions) {
        auto chunkPos = Chunker::PositionToChunkCoord(position, GRID_SIZE);
        uint32_t chunkKey = Chunker::GetKeyFromHash(Chunker::HashChunk(chunkPos.x, chunkPos.y));

        //std::cout << startIndices[chunkKey] << "\n";
        if (startIndices[chunkKey] == NULL || startIndices[chunkKey] == INT_MAX) { continue; };

        auto& start = spatialLookup[startIndices[chunkKey]];

        for (int i = std::get<0>(start); i < spatialLookup.size(); ++i) {
            auto& entityPair = spatialLookup[i];

            //std::cout << (std::get<0>(entityPair) != INT_MAX ? std::get<2>(entityPair)->getId() : INT_MAX);

            if (std::get<0>(entityPair) == chunkKey && std::get<0>(entityPair) != INT_MAX) {

                //std::cout << entityPair.second->getId() << "\n";
                //std::cout << id << " ID \n";

                if (id != NULL && std::get<2>(entityPair)->getId() == id) { continue; }

                float t_dist = (std::get<2>(entityPair)->getPosition() - pos).lengthSquared();

                if (t_dist < dist) {
                    dist = t_dist;
                    closest = std::get<1>(entityPair);
                    //std::cout << "Stickfigure found\n";
                }
            }
        }
    }
#ifdef DEBUG
    if (closest == nullptr) {
        std::cout << "NO STICKFIGURE NEARBY\n";
    }
    else {
        std::cout << closest.second->getId() << " is nearby\n";
    }
#endif

    return closest;
}

void Chunker::update(std::vector<std::shared_ptr<Stickfigure>>& gameEntities) {
    spatialLookup.clear();

    spatialLookup.resize(gameEntities.size());
    startIndices.resize(gameEntities.size());
    
    for (int i = 0; i < gameEntities.size(); i++) {
        auto& entity = gameEntities[i];

        if (entity->getPosition().x <= 2000.f && entity->getPosition().x >= -100.f &&
            entity->getPosition().y <= 1200.f && entity->getPosition().y >= -100.f) {
            auto chunkPos = Chunker::PositionToChunkCoord(entity->getPosition(), GRID_SIZE);
            uint32_t chunkKey = Chunker::GetKeyFromHash(Chunker::HashChunk(chunkPos.x, chunkPos.y));

            spatialLookup[i] = { chunkKey, i, entity };
        }
        else {
            spatialLookup[i] = { INT_MAX, i, NULL };
        }

        startIndices[i] = INT_MAX;
    }

    std::sort(spatialLookup.begin(), spatialLookup.end());

    for (int i = 0; i < gameEntities.size(); i++) {
        uint32_t key = std::get<0>(spatialLookup[i]);
        uint32_t keyPrev = i == 0 ? INT_MAX : std::get<0>(spatialLookup[i - 1]);

        if (key != keyPrev && key != INT_MAX)
            startIndices[key] = i;
    }
}

void Chunker::render(sf::RenderTarget* target) {
    for (int i = 0; i < spatialLookup.size(); i++) {
        uint32_t key = std::get<0>(spatialLookup[i]);
        uint32_t keyPrev = i == 0 ? INT_MAX : std::get<0>(spatialLookup[i - 1]);

        if (key != keyPrev && key != INT_MAX) {
            auto chunkPos = Chunker::PositionToChunkCoord(std::get<2>(spatialLookup[i])->getPosition(), GRID_SIZE);
            hitboxComp->update(chunkPos.x * GRID_SIZE, chunkPos.y * GRID_SIZE);
            hitboxComp->render(*target);
        }
    }
}