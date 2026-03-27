#include "stdafx.h"
#include "TileMap.h"

TileMap::TileMap(sf::Vector3i chunkPos, float gridSize, unsigned width, unsigned height) {
    this->gridSizeF = gridSize;
    this->gridSizeU = static_cast<unsigned>(this->gridSizeF);
    this->maxSize.x = width;
    this->maxSize.y = height;
    this->layers = 2;

    this->chunkPos = chunkPos;
    this->trueChunkPos = { chunkPos.x * gridSizeF, chunkPos.y * gridSizeF, chunkPos.z * gridSizeF };

    this->map.reserve(this->maxSize.x);
    for (size_t x = 0; x < this->maxSize.x; x++) {
        this->map.push_back(std::vector<std::vector<Tile*>>());
        for (size_t y = 0; y < this->maxSize.y; y++) {
            this->map[x].reserve(this->maxSize.y);
            this->map[x].push_back(std::vector<Tile*>());
            for (size_t z = 0; z < this->maxSize.y; z++) {
                this->map[x][y].reserve(this->maxSize.y);
                this->map[x][y].push_back(nullptr);
            }
        }
    }

    if (!this->tileSheet.loadFromFile("Resources/Images/Tiles/tileset_ELD.png"))
        std::cout << "ERROR::TILEMAP::FAILED TO LOAD TILEMAP grass_sprite.png \n";


}

TileMap::~TileMap() {
    for (size_t x = 0; x < this->maxSize.x; x++) {
        for (size_t y = 0; y < this->maxSize.y; y++) {
            for (size_t z = 0; z < this->maxSize.y; z++) {
                delete this->map[x][y][z];
            }
        }
    }

    this->map.clear();
}

const sf::Texture* TileMap::getTileSheet() const {
    return &this->tileSheet;
}

void TileMap::saveToFile(const std::string file_name)
{
    /*
    Format:

    Main
    Size x y
    gridSize
    layers

    All tiles:

    gridPos x y, Texture Rect x y w h
    */

    std::ofstream out_file;

    out_file.open(file_name);

    if (out_file.is_open()) {
        out_file << this->maxSize.x << " " << this->maxSize.y << "\n"
            << this->gridSizeU << "\n"
            << this->layers << "\n";
                 //<< this->

        for (size_t x = 0; x < this->maxSize.x; x++) {
            for (size_t y = 0; y < this->maxSize.y; y++) {
                for (size_t z = 0; z < this->layers; z++) {
                    delete this->map[x][y][z];
                }
            }
        }
    }
    else {
        std::cout << "ERROR::TILEMAP::FAILED TO SAVE FILE: " << file_name;
    }

    out_file.close();
}

void TileMap::loadFromFile(const std::string path)
{

}

void TileMap::addTile(const int x, const int y, const int z, const sf::IntRect& texture_rect, TileType type) {
    std::cout << y - this->chunkPos.y << "\n";
    std::cout << x - this->chunkPos.x << "\n";
    if (static_cast<unsigned>(x - this->chunkPos.x) < this->maxSize.x &&
        static_cast<unsigned>(y - this->chunkPos.y) < this->maxSize.y &&
        static_cast<unsigned>(z - this->chunkPos.z) < this->maxSize.y) {
        if (this->map[x - this->chunkPos.x][y - this->chunkPos.y][z - this->chunkPos.z] == nullptr) {
            this->map[x - this->chunkPos.x][y - this->chunkPos.y][z - this->chunkPos.z] = new Tile(x * this->gridSizeF, (y - z) * this->gridSizeF, this->gridSizeF, this->tileSheet, texture_rect);
        }
        else {
            if (this->map[x - this->chunkPos.x][y - this->chunkPos.y][z - this->chunkPos.z]->getTopIntRect() != texture_rect)
                this->map[x - this->chunkPos.x][y - this->chunkPos.y][z - this->chunkPos.z]->addTexRect(texture_rect);
        }
    }
}

void TileMap::addTile(const int x, const int y, const int z, float width, float height, sf::Texture& text, const sf::IntRect& texture_rect, TileType type)
{
    if (static_cast<unsigned>(x - this->chunkPos.x) < this->maxSize.x &&
        static_cast<unsigned>(y - this->chunkPos.y) < this->maxSize.y &&
        static_cast<unsigned>(z - this->chunkPos.z) < this->maxSize.y) {
        if (this->map[x - this->chunkPos.x][y - this->chunkPos.y][z - this->chunkPos.z] == nullptr) {
            this->map[x - this->chunkPos.x][y - this->chunkPos.y][z - this->chunkPos.z] = new Tile(x * this->gridSizeF, (y - z) * this->gridSizeF, this->gridSizeF, 128.f, text, texture_rect);
        }
        else {
            if (this->map[x - this->chunkPos.x][y - this->chunkPos.y][z - this->chunkPos.z]->getTopIntRect() != texture_rect)
                this->map[x - this->chunkPos.x][y - this->chunkPos.y][z - this->chunkPos.z]->addTexRect(texture_rect);
        }
    }
}

void TileMap::removeTile(const int x, const int y, const int z) {
    if (static_cast<unsigned>(x - this->chunkPos.x) < this->maxSize.x &&
        static_cast<unsigned>(y - this->chunkPos.y) < this->maxSize.y &&
        static_cast<unsigned>(z - this->chunkPos.z) < this->maxSize.y) {
        if (this->map[x - this->chunkPos.x][y - this->chunkPos.y][z - this->chunkPos.z] != nullptr) {
            std::cout << "NOT NULLPTR \n";
            if (this->map[x - this->chunkPos.x][y - this->chunkPos.y][z - this->chunkPos.z]->isSubLayerEmpty()) {
                delete this->map[x - this->chunkPos.x][y - this->chunkPos.y][z - this->chunkPos.z];
                this->map[x - this->chunkPos.x][y - this->chunkPos.y][z - this->chunkPos.z] = nullptr;
            }
            else
            {
                this->map[x - this->chunkPos.x][y - this->chunkPos.y][z - this->chunkPos.z]->removeTopTexRect();
            }
        }
        else
        {
            std::cout << "NULLPTR\n";
        }
    }
}

void TileMap::update(sf::Texture& texture) {
    for (auto& x : this->map) {
        for (auto y = x.begin(); y != x.end(); ++y) {
            for (auto* z : *y) {
                if (z != nullptr)
                    z->update();
            }
        }
    }
}

void TileMap::render(sf::RenderTarget& target) {
    sf::RectangleShape shp = sf::RectangleShape();
    shp.setFillColor(sf::Color::Transparent);
    shp.setOutlineThickness(12.f);
    shp.setOutlineColor(sf::Color(30, 0, 0, 255));
    shp.setSize({ this->maxSize.x * this->gridSizeF, (this->maxSize.y - 1) * this->gridSizeF });
    shp.setPosition({ this->trueChunkPos.x, this->trueChunkPos.y - (this->trueChunkPos.z + (this->maxSize.y - 1) * this->gridSizeF) });

    target.draw(shp);

    shp.setOutlineThickness(9.f);
    shp.setOutlineColor(sf::Color(60, 0, 0, 255));
    shp.setSize({ this->maxSize.x * this->gridSizeF, this->maxSize.y * this->gridSizeF });
    shp.setPosition({ this->trueChunkPos.x, this->trueChunkPos.y });

    target.draw(shp);

    for (auto& x : this->map) {
        for (auto y = x.begin(); y != x.end(); ++y) {
            for (auto* z : *y) {
                if (z != nullptr)
                    z->render(target);
            }
        }
    }

    shp.setOutlineThickness(6.f);
    shp.setOutlineColor(sf::Color(120, 0, 0, 255));
    shp.setSize({ this->maxSize.x * this->gridSizeF, this->maxSize.y * this->gridSizeF });
    shp.setPosition({ this->trueChunkPos.x, this->trueChunkPos.y - (this->trueChunkPos.z + (this->maxSize.y - 1) * this->gridSizeF) });

    target.draw(shp);

    shp.setOutlineThickness(3.f);
    shp.setOutlineColor(sf::Color(255, 0, 0, 255));
    shp.setSize({ this->maxSize.x * this->gridSizeF, (this->maxSize.y - 1) * this->gridSizeF });
    shp.setPosition({ this->trueChunkPos.x, this->trueChunkPos.y + (this->maxSize.y - 1) * this->gridSizeF - ((this->trueChunkPos.z - this->gridSizeF) + (this->maxSize.y - 1) * this->gridSizeF) });

    target.draw(shp);
}