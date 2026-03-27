#pragma once
#include "Tile.h"

enum TileType
{
	FLOOR,
	ROOF,
	WALL,
};

class TileChunk : public sf::Drawable, public sf::Transformable {
private:
	sf::Vector3i chunk_pos;
	
	float        grid_size_f;
	unsigned     grid_size_u;
	unsigned     chunk_extent;

	sf::Texture  tilesheet;

	std::vector<Tile*> map;

	void draw(sf::RenderTarget& target, sf::RenderStates states) const override
	{
		// apply the entity's transform -- combine it with the one that was passed by the caller
		states.transform *= getTransform(); // getTransform() is defined by sf::Transformable

		// apply the texture
		states.texture = &m_texture;

		// draw the vertex array
		target.draw(m_vertices, states);
	}

	sf::VertexArray m_vertices;
	sf::Texture     m_texture;

public:
	TileChunk(sf::Vector3i chunkPos, float gridSize, unsigned chunkExtent)
	{
		chunk_extent = chunkExtent;
		chunk_pos = sf::Vector3i(chunkPos.x * gridSize, chunkPos.y * gridSize, chunkPos.z * gridSize);
		grid_size_f = gridSize;
		grid_size_u = static_cast<unsigned>(gridSize);

		map.resize(chunk_extent * chunk_extent * chunk_extent);

		this->generate();
	};

	//const sf::Texture* getTileSheet() const;

	//void addTile(const int x, const int y, const int z, const sf::IntRect& texture_rect, TileType type);
	//void addTile(const int x, const int y, const int z, float width, float height, sf::Texture& text, const sf::IntRect& texture_rect, TileType type);
	//void removeTile(const int x, const int y, const int z);

	bool generate() 
	{
		m_vertices.setPrimitiveType(sf::PrimitiveType::Triangles);
		m_vertices.resize(chunk_extent * chunk_extent * chunk_extent * 6);

		std::cout << chunk_extent << " extent\n";

		// populate the vertex array, with two triangles per tile
		for (int k = chunk_extent - 1; k >= 0; --k)
		{
			std::cout << k << " k pos\n";
			for (int j = chunk_extent - 1; j >= 0; --j)
			{
				for (unsigned i = 0; i < chunk_extent; ++i)
				{
					
					// get the current tile number
					//Tile* tile = map[i][j][k];

					// find its position in the tileset texture
					//const int tu = tileNumber % (m_tileset.getSize().x / tileSize.x);
					//const int tv = tileNumber / (m_tileset.getSize().x / tileSize.x);

					// get a pointer to the triangles' vertices of the current tile
					sf::Vertex* triangles = &m_vertices[(k + chunk_extent * (j + chunk_extent * i)) * 6];

					auto true_pos = sf::Vector2f(chunk_pos.x, chunk_pos.y - chunk_pos.z);

					// define the 6 corners of the two triangles
					triangles[0].position = true_pos + sf::Vector2f(i * grid_size_u, j * grid_size_u + k * grid_size_u);
					triangles[1].position = true_pos + sf::Vector2f((i + 1) * grid_size_u, j * grid_size_u + k * grid_size_u);
					triangles[2].position = true_pos + sf::Vector2f(i * grid_size_u, (j + 1) * grid_size_u + k * grid_size_u);
					triangles[3].position = true_pos + sf::Vector2f(i * grid_size_u, (j + 1) * grid_size_u + k * grid_size_u);
					triangles[4].position = true_pos + sf::Vector2f((i + 1) * grid_size_u, j * grid_size_u + k * grid_size_u);
					triangles[5].position = true_pos + sf::Vector2f((i + 1) * grid_size_u, (j + 1) * grid_size_u + k * grid_size_u);

					// define colors for all 6 corners of the two triangles

					/*triangles[0].color = sf::Color(0, 0, 100, 20);
					triangles[1].color = sf::Color(0, 0, 100, 20);
					triangles[2].color = sf::Color(0, 0, 100, 20);
					triangles[3].color = sf::Color(0, 0, 100, 20);
					triangles[4].color = sf::Color(0, 0, 100, 20);
					triangles[5].color = sf::Color(0, 0, 100, 20);*/

					triangles[0].color = sf::Color(0, 0, 255 - k * (255 / chunk_extent), 20);
					triangles[1].color = sf::Color(0, 0, 255 - k * (255 / chunk_extent), 20);
					triangles[2].color = sf::Color(0, 0, 255 - k * (255 / chunk_extent), 20);
					triangles[3].color = sf::Color(0, 0, 255 - k * (255 / chunk_extent), 20);
					triangles[4].color = sf::Color(0, 0, 255 - k * (255 / chunk_extent), 20);
					triangles[5].color = sf::Color(0, 0, 255 - k * (255 / chunk_extent), 20);

					if (k == chunk_extent - 1)
					{
						/*triangles[0].color = sf::Color(0, 0, 100);
						triangles[1].color = sf::Color(0, 0, 100);
						triangles[2].color = sf::Color(0, 0, 100);
						triangles[3].color = sf::Color(0, 0, 100);
						triangles[4].color = sf::Color(0, 0, 100);
						triangles[5].color = sf::Color(0, 0, 100);*/

						/*triangles[0].color = sf::Color(0, 0, 255 - k * (255 / chunk_extent));
						triangles[1].color = sf::Color(0, 0, 255 - k * (255 / chunk_extent));
						triangles[2].color = sf::Color(0, 0, 255 - k * (255 / chunk_extent));
						triangles[3].color = sf::Color(0, 0, 255 - k * (255 / chunk_extent));
						triangles[4].color = sf::Color(0, 0, 255 - k * (255 / chunk_extent));
						triangles[5].color = sf::Color(0, 0, 255 - k * (255 / chunk_extent));*/

						/*triangles[0].color = sf::Color(0, 0, 0, 0);
						triangles[1].color = sf::Color(0, 0, 0, 0);
						triangles[2].color = sf::Color(0, 0, 0, 0);
						triangles[3].color = sf::Color(0, 0, 0, 0);
						triangles[4].color = sf::Color(0, 0, 0, 0);
						triangles[5].color = sf::Color(0, 0, 0, 0);*/
					}

					// define the 6 matching texture coordinates
					//triangles[0].texCoords = sf::Vector2f(tu * tileSize.x, tv * tileSize.y);
					//triangles[1].texCoords = sf::Vector2f((tu + 1) * tileSize.x, tv * tileSize.y);
					//triangles[2].texCoords = sf::Vector2f(tu * tileSize.x, (tv + 1) * tileSize.y);
					//triangles[3].texCoords = sf::Vector2f(tu * tileSize.x, (tv + 1) * tileSize.y);
					//triangles[4].texCoords = sf::Vector2f((tu + 1) * tileSize.x, tv * tileSize.y);
					//triangles[5].texCoords = sf::Vector2f((tu + 1) * tileSize.x, (tv + 1) * tileSize.y);
				}
			}
		}

		return true;
	}
};

class TileMap {
private:
	sf::Vector3i chunkPos;
	sf::Vector3f trueChunkPos;

	float gridSizeF;
	unsigned gridSizeU;
	sf::Vector2u maxSize;
	unsigned layers;
	std::vector<std::vector<std::vector<Tile*>>> map;

	sf::Texture tileSheet;

public:
	TileMap(sf::Vector3i chunkPos, float gridSize, unsigned width, unsigned height);
	virtual ~TileMap();

	//Accessors
	const sf::Texture* getTileSheet() const;

	void saveToFile(const std::string path);
	void loadFromFile(const std::string path);

	void addTile(const int x, const int y, const int z, const sf::IntRect& texture_rect, TileType type);
	void addTile(const int x, const int y, const int z, float width, float height, sf::Texture& text, const sf::IntRect& texture_rect, TileType type);
	void removeTile(const int x, const int y, const int z);

	void update(sf::Texture& texture);
	void render(sf::RenderTarget& target);
};
