#pragma once
#include "../utils/Bitmask.h"
#include "../entities/Entity.h"
#include"../components/Archetype.h"
#include"../components/PackedArray.h"
#include <SFML/Graphics.hpp>

//forward declarations
class Game;

class System
{
public:
	virtual void update(Game* game, Entity* entity, float elapsed) = 0;
	bool validate(Entity* entity) 
	{
		if (componentMask.getMask() == 0) return false;
		return entity->hasComponent(componentMask);
	}
	bool validate(Archetype* archetype)
	{
		if (componentMask.getMask() == 0) return false;
		return archetype->hasComponent(componentMask);
	}
	void InitPackedArray(int size)
	{
		packedArray = PackedArray(size);
	}
	void addEntity(std::shared_ptr<Entity> entity)
	{
		packedArray.addEntity(entity);
	}
	PackedArray &getPackedArray()
	{
		return packedArray;
	}
protected:
	Bitmask componentMask;
	PackedArray packedArray = NULL;
};

class TTLsystem : public System
{
public:
	TTLsystem();
	void update(Game* game, Entity* entity, float elapsed) override;
};

class InputSystem : public System
{
public:
	InputSystem();
	void update(Game* game, Entity* entity, float elapsed) override;
};

class MovementSystem : public System
{
public:
	MovementSystem();
	void update(Game* game, Entity* entity, float elapsed) override;
};

class GraphicsSystem : public System
{
public:
	GraphicsSystem();
	void update(Game* game, Entity* entity, float elapsed) override;
};

class ColliderSystem : public System
{
public:
	ColliderSystem();
	void update(Game* game, Entity* entity, float elapsed) override;
};

class GameplaySystem : public System 
{
public:
	GameplaySystem();
	void update(Game* game, Entity* entity, float elapsed) override;
};

class PrintDebugSystem : public System
{
public:
	PrintDebugSystem();
	void update(Game* game, Entity* entity, float elapsed) override;
};
