#pragma once
#include "Entity.h"
#include "../components/GraphicsComponent.h"

class ColliderComponent;

class Potion : public Entity
{
public:
	Potion() : Entity(EntityType::POTION) {}
	~Potion() {}

	void init(const std::string& textureFile, std::shared_ptr <GraphicsComponent> gc) override
	{
		// III.C (1/2) Call the init() function in Entity to initalize this object
		Entity::init(textureFile, gc);
		// VIII.C (1/2) Set the top left and bottom right corners of the bounding box for this entity.
		collider = std::make_shared<ColliderComponent>(spriteComponent->getBboxSize(), position->getPos());
		addComponent(collider);
	}

	virtual std::shared_ptr<ColliderComponent> getCollider() override { return collider; }

	int getHealth() const { return potionHealth; }
	

protected:
	const int potionHealth = 10;
	std::shared_ptr<ColliderComponent> collider;
};


class Log : public Entity
{
public:
	Log() : Entity(EntityType::LOG) {}
	~Log() {}

	void init(const std::string& textureFile, std::shared_ptr <GraphicsComponent> gc) override
	{
		// III.C (2/2) Call the init() function in Entity to initalize this object
		Entity::init(textureFile, gc);
		// VIII.C (2/2) Set the top left and bottom right corners of the bounding box for this entity.
		collider = std::make_shared<ColliderComponent>(spriteComponent->getBboxSize(), position->getPos());
		addComponent(collider);
	}

	virtual std::shared_ptr<ColliderComponent> getCollider() override { return collider; }

	int getWood() const { return woodAdded; }

protected:
	const int woodAdded = 15;
	std::shared_ptr<ColliderComponent> collider;
};