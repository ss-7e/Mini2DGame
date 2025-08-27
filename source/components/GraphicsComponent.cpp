#include "../../include/components/GraphicsComponent.h"
#include "../../include/graphics/SpriteSheet.h"
#include "../../include/entities/Entity.h"

void SpriteGraphicsComponent::init(const std::string& SpriteFile)
{
	texture.loadFromFile(SpriteFile);
	sprite.setTexture(texture);
	sprite.setScale(spriteScale, spriteScale);
}

void SpriteGraphicsComponent::update(Entity& entity, float elapsed)
{
	sprite.setPosition(entity.getPosition().x, entity.getPosition().y);
}

Vector2f SpriteGraphicsComponent::getBboxSize() const
{
	return Vector2f(texture.getSize().x * sprite.getScale().x, texture.getSize().y * sprite.getScale().y);
}


void SpriteSheetGraphicsComponent::init(const std::string& spriteSheetFile)
{
	spriteSheet.loadSheet(spriteSheetFile);
	spriteSheet.setAnimation("Idle", true, true);
}

void SpriteSheetGraphicsComponent::update(Entity& entity, float elapsed)
{// Update sprite sheet
	spriteSheet.setSpritePosition(sf::Vector2f(entity.getPosition().x, entity.getPosition().y));
	spriteSheet.update(elapsed);
}

Vector2f SpriteSheetGraphicsComponent::getBboxSize() const
{
	return Vector2f(spriteSheet.getSpriteSize().x * spriteSheet.getSpriteScale().x,
		spriteSheet.getSpriteSize().y * spriteSheet.getSpriteScale().y);
}
