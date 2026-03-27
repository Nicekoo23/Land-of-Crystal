#include "stdafx.h"
#include "ResourceRegistry.h"


std::unordered_map<std::string, std::shared_ptr<sf::Texture>> ResourceRegistry::textures;
std::unordered_map<std::string, std::shared_ptr<tex::TextureAtlas>> ResourceRegistry::textureAtlases;


void ResourceRegistry::init()
{

}

void ResourceRegistry::loadTexture(const std::string path, const std::string name)
{
	try
	{
		textures.insert({
			name,
			std::make_shared<sf::Texture>(
				sf::Texture(path, false)
				)
			});
	}
	catch (std::string error)
	{
		std::cout << "EXCEPTION::" + error + " NAMED " + name;
	}
}

void ResourceRegistry::loadTextureAtlas(const std::string path, const std::string name, sf::Vector2i tile_extent)
{
	try
	{
		textureAtlases.insert({
			name,
			std::make_shared<tex::TextureAtlas>(
				tex::TextureAtlas(path, tile_extent)
				)
			});
	}
	catch (std::string error)
	{
		std::cout << "EXCEPTION::" + error + " NAMED " + name;
	}
}

void ResourceRegistry::loadAllTexturesAtPath(const std::string path)
{
	if (path.find(".png") != std::string::npos)
	{

	}
	else if (path.find(".atl") != std::string::npos)
	{

	}
}