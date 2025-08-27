#include "../../include/components/PackedArray.h"

void PackedArray::addEntity(std::shared_ptr<Entity> entity)
{
	int entityID = entity->getID();
	sparseArray[entityID] = static_cast<unsigned int>(entities.size());
	entities.push_back(entity);
}

void PackedArray::removeEntity(std::shared_ptr<Entity> entity)
{
	int entityID = entity->getID();
	entities[sparseArray[entityID]] = entities.back();
	sparseArray[entities.back()->getID()] = sparseArray[entityID];
	sparseArray[entityID] = -1;
	entities.pop_back();
}

std::shared_ptr<Entity> PackedArray::getEntity(int entityID) const
{
	if (sparseArray[entityID] == -1)
		return nullptr;
	return entities[sparseArray[entityID]];
}
