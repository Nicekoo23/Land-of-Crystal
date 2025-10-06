#include "stdafx.h"
#include "Chunk.h"

Chunk::Chunk(sf::Vector2f chunkPos, float gridSize) {
    this->chunkPos = chunkPos;
    this->maxSize = sf::Vector2f(gridSize, gridSize);

    hitboxComp = std::shared_ptr<HitboxComp>(new HitboxComp(
        chunkPos.x, chunkPos.y,
        100, 100
    ));

    //if (!this->tileSheet.loadFromFile("Resources/Images/Tiles/grass_sprite.png"))
        //std::cout << "ERROR::TILEMAP::FAILED TO LOAD TILEMAP grass_sprite.png \n";


}

Chunk::~Chunk() {
    this->hitboxComp.reset();
}

//const sf::Texture* Chunker::getTileSheet() const {
    //return &this->tileSheet;
//}

bool Chunk::isWithinChunk(float xpos, float ypos) {
    return true;
}

void Chunk::update(const float& dt) {
    /*for (int i = 0; i < this->entities.size(); i++) {
        if (entities[i] == nullptr) {
            continue;
        }

        entities[i]->update(dt);
        auto pos = entities[i]->getPosition();

        if (pos.x < chunkPos.x || pos.x >= chunkPos.x + 200 ||
            pos.y < chunkPos.y || pos.y >= chunkPos.y + 200) {
            //entities[i].reset();
            //entities.erase(i);
        }
    }*/
}

void Chunk::render(sf::RenderTarget* target) {
    hitboxComp->render(*target);

    //for (auto& entity : this->entities) {
        //entity->render(*target);
    //}
}