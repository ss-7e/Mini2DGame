#pragma once
#include "../utils/Vector2.h"
#include "../graphics/Window.h"

class TileTexture
{
private:
	sf::Texture texture;
public:
	TileTexture() = default;
	TileTexture(sf::Texture& tex)
	{
		texture = tex;
	}
	sf::Texture& getTexture() { return texture; }
	sf::Vector2u getSize() const { return texture.getSize(); }
};