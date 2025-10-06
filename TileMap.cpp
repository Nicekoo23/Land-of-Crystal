#include "stdafx.h"
#include "TileMap.h"

TileMap::TileMap(float gridSize, unsigned width, unsigned height) {
    this->gridSizeF = gridSize;
    this->gridSizeU = static_cast<unsigned>(this->gridSizeF);
    this->maxSize.x = width;
    this->maxSize.y = height;
    this->layers = 2;

    this->map.reserve(this->maxSize.x);
    for (size_t x = 0; x < this->maxSize.x; x++) {
        this->map.push_back(std::vector<std::vector<Tile*>>());
        for (size_t y = 0; y < this->maxSize.y; y++) {
            this->map[x].reserve(this->maxSize.y);
            this->map[x].push_back(std::vector<Tile*>());
            for (size_t z = 0; z < this->layers; z++) {
                this->map[x][y].reserve(this->layers);
                this->map[x][y].push_back(nullptr);
            }
        }
    }

    if (!this->tileSheet.loadFromFile("Resources/Images/Tiles/grass_sprite.png"))
        std::cout << "ERROR::TILEMAP::FAILED TO LOAD TILEMAP grass_sprite.png \n";


}

TileMap::~TileMap() {
    for (size_t x = 0; x < this->maxSize.x; x++) {
        for (size_t y = 0; y < this->maxSize.y; y++) {
            for (size_t z = 0; z < this->layers; z++) {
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

void TileMap::addTile(const unsigned x, const unsigned y, const unsigned z, const sf::IntRect& texture_rect) {
    if (x < this->maxSize.x && 
        y < this->maxSize.y &&
        z < this->layers) {
        if (this->map[x][y][z] == nullptr) {
            this->map[x][y][z] = new Tile(x * this->gridSizeF, y * this->gridSizeF, this->gridSizeF, this->tileSheet, texture_rect);
        }
        else {
            if (this->map[x][y][z]->getTopIntRect() != texture_rect)
                this->map[x][y][z]->addTexRect(texture_rect);
        }
    }
}

void TileMap::addTile(const unsigned x, const unsigned y, const unsigned z, float width, float height, sf::Texture& text, const sf::IntRect& texture_rect)
{
    if (x < this->maxSize.x &&
        y < this->maxSize.y &&
        z < this->layers) {
        if (this->map[x][y][z] == nullptr) {
            this->map[x][y][z] = new Tile(x * this->gridSizeF, y * this->gridSizeF, this->gridSizeF, 128.f, text, texture_rect);
        }
        else {
            if (this->map[x][y][z]->getTopIntRect() != texture_rect)
                this->map[x][y][z]->addTexRect(texture_rect);
        }
    }
}

void TileMap::removeTile(const unsigned x, const unsigned y, const unsigned z) {
    if (x < this->maxSize.x &&
        y < this->maxSize.y &&
        z < this->layers) {
        if (this->map[x][y][z] != nullptr) {
            if (this->map[x][y][z]->isSubLayerEmpty()) {
                delete this->map[x][y][z];
                this->map[x][y][z] = nullptr;
            }
            else
            {
                this->map[x][y][z]->removeTopTexRect();
            }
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
    for (auto& x : this->map) {
        for (auto y = x.begin(); y != x.end(); ++y) {
            for (auto* z : *y) {
                if (z != nullptr)
                    z->render(target);
            }
        }
    }
}