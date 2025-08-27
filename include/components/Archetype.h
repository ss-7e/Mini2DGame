#pragma once
#include"Components.h"
#include "../utils/Bitmask.h"

class Archetype
{
public:
	bool hasComponent(Bitmask mask) const { return componentSet.contains(mask); }
	std::vector<std::shared_ptr<Entity>>& getEntities() { return entities; }
	Bitmask getComponentSet() const { return componentSet; }
	void addEntity(std::shared_ptr<Entity> entity) { entities.push_back(entity); }
protected:
	Bitmask componentSet;
	std::vector<std::shared_ptr<Entity>> entities;
};

class ArchetypePlayer : public Archetype
{
public:
	ArchetypePlayer() {
		componentSet.turnOnBit(static_cast<unsigned int>(ComponentID::VELOCITY)); 
		componentSet.toggleBit(static_cast<unsigned int>(ComponentID::COLLIDER));
		componentSet.turnOnBit(static_cast<unsigned int>(ComponentID::POSITION));
		componentSet.turnOnBit(static_cast<unsigned int>(ComponentID::PLAYERINPUT));
		componentSet.turnOnBit(static_cast<unsigned int>(ComponentID::HEALTH));
		componentSet.turnOnBit(static_cast<unsigned int>(ComponentID::GRAPHICS));
		componentSet.turnOnBit(static_cast<unsigned int>(ComponentID::LOGIC));
	}
};

class ArchetypeObject: public Archetype
{
public:
	ArchetypeObject() {
		componentSet.turnOnBit(static_cast<unsigned int>(ComponentID::GRAPHICS));
		componentSet.turnOnBit(static_cast<unsigned int>(ComponentID::POSITION));
		componentSet.turnOnBit(static_cast<unsigned int>(ComponentID::COLLIDER));
	}
};

class ArchetypeFire : public Archetype
{
public:
	ArchetypeFire() {
		componentSet.turnOnBit(static_cast<unsigned int>(ComponentID::GRAPHICS));
		componentSet.turnOnBit(static_cast<unsigned int>(ComponentID::POSITION));
		componentSet.turnOnBit(static_cast<unsigned int>(ComponentID::VELOCITY));
		componentSet.turnOnBit(static_cast<unsigned int>(ComponentID::TTL));
	}
};

