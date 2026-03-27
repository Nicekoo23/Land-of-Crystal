#pragma once


namespace tex
{
	class TextureAtlas
	{
	private:
		sf::Vector2i tile_extent;
		sf::Vector2i matrix_size;

		sf::Texture atlas_origin;
		sf::Image atlas_origin_image;
		std::vector<sf::Texture> atlas_pieces;

		bool sliced = false;

		void sliceAtlas()
		{
			if (sliced)
				return;

#pragma warning( push )
#pragma warning( disable : 4101 )

			sf::Vector2u texture_size = atlas_origin_image.getSize();
			int rows = texture_size.x / tile_extent.x;
			int columns = texture_size.y / tile_extent.y;

			matrix_size = { rows, columns };

			atlas_pieces.reserve(rows * columns);

			for (int i = 0; i < columns; ++i)
			{
				for (int j = 0; j < rows; ++j)
				{
					atlas_pieces[j + i * rows].loadFromImage(
						atlas_origin_image, 
						false, 
						sf::IntRect(
							{ j * tile_extent.x, i * tile_extent.y }, 
							tile_extent
					)
					);

					atlas_pieces[j + i * rows].setRepeated(true);
				}
			}
#pragma warning( pop )

			sliced = true;
		}
	public:
		TextureAtlas(const std::string path, sf::Vector2i tile_extent)
		{
			atlas_origin = sf::Texture();

			if (!atlas_origin.loadFromFile(path))
				throw "ATLAS_CREATION::FAILED TO LOAD TEXTURE ATLAS AT PATH " + path;


			this->tile_extent = tile_extent;
			atlas_origin_image = atlas_origin.copyToImage();
			this->matrix_size = { 0,0 };
		};

		~TextureAtlas()
		{

		}

		// grid coords are in integral numbers that represent each sub image
		[[nodiscard]] const sf::Texture& getSubImage(sf::Vector2i gridCoord)
		{
			if (!sliced)
				sliceAtlas();

			return atlas_pieces[gridCoord.x + gridCoord.y * matrix_size.x];
		}

		[[nodiscard]] const sf::Texture& getAtlas() const { return atlas_origin; }
	};
};


class ResourceRegistry
{
private:
	static std::unordered_map<std::string, std::shared_ptr<sf::Texture>> textures;
	static std::unordered_map<std::string, std::shared_ptr<tex::TextureAtlas>> textureAtlases;
public:
	static void init();

	static void loadTexture(const std::string path, const std::string name);
	static void loadTextureAtlas(const std::string path, const std::string name, sf::Vector2i tile_extent);
	static void loadAllTexturesAtPath(std::string path);

	[[nodiscard]] static std::shared_ptr<tex::TextureAtlas> getTextureAtlas(std::string name)
	{
		return textureAtlases[name];
	}

	static void cleanup();
};

