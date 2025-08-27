#include "../../include/entities/Player.h"
#include "../../include/graphics/AnimBase.h"
#include "../../include/entities/Fire.h"
#include "../../include/core/Game.h"
#include "../../include/core/Command.h"
#include "../../include/core/InputHandler.h"
#include "../../include/entities/Entity.h"
#include"../../include/components/HealthComponent.h"
#include"../../include/components/GraphicsComponent.h"
#include"../../include/components/ColliderComponent.h"
#include"../../include/components/PlayerStateComponent.h"
#include"../../include/components/Components.h"
#include <iostream>


Player::Player() : 
	Entity(EntityType::PLAYER), 
	attacking(false), 
	shouting(false), 
	woodCount(0), 
	shootCooldown(0)
{
	// VI.B: Create the unique pointer to the PlayerInputHandler object
	input = std::make_shared<InputComponent>();
	addComponent(input);

	velocity = std::make_shared<VelocityComponent>(playerSpeed);
	addComponent(velocity);

	playerHealth = std::make_shared<HealthComponent>(startingHealth, maxHealth);

	state = std::make_shared<PlayerLogicComponent>();
	addComponent(state);
}

Player::~Player() {}

void Player::init(const std::string& textureFile, std::shared_ptr<GraphicsComponent> gc) 
{
	Entity::init(textureFile, gc);
	collider = std::make_shared<ColliderComponent>(spriteComponent->getBboxSize(), position->getPos());
	addComponent(collider);
}

void Player::positionSprite(int row, int col, int spriteWH, float tileScale)
{
	sf::Vector2f scaleV2f = getSpriteScale();
	sf::Vector2i textureSize = getTextureSize();

	float x = col * spriteWH * tileScale;
	float y = (row)*spriteWH * tileScale;
	float spriteSizeY = scaleV2f.y * textureSize.y;
	float cntrFactorY = ((spriteWH * tileScale) - spriteSizeY);	// to align to lower side of the tile.
	float cntrFactorX = cntrFactorY * 0.5f;						//to center horizontally

	setPosition(x + cntrFactorX, y + cntrFactorY);
	velocity->setVelocity(0.0f, 0.0f);
}

bool Player::collidesWith(Entity& other)
{
	if (other.getCollider() == NULL) return false;
	return collider->interesects(other.getCollider()->getBoundingBox());
}
