#pragma once
#include <vector>
#include "Components.h"
#include "../entities/Entity.h"

class PackedArray
{
public:
	PackedArray(int entitiesNum) : sparseArray(entitiesNum, -1) {}
	void addEntity(std::shared_ptr<Entity> entity);
	void removeEntity(std::shared_ptr<Entity> entity);
	std::vector<std::shared_ptr<Entity>> getEntities() const { return entities; }
	std::shared_ptr<Entity> getEntity(int entityID) const;
private:
	std::vector<int> sparseArray;
	std::vector<std::shared_ptr<Entity>> entities;
};