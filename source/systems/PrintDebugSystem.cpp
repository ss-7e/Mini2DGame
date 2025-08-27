#include "../../include/systems/Systems.h"
#include "../../include/components/Components.h"
#include "../../include/core/Game.h"
#include<iostream>

PrintDebugSystem::PrintDebugSystem() 
{
	componentMask.turnOnBit(static_cast<unsigned int>(ComponentID::COLLIDER));
}

void PrintDebugSystem::update(Game* game, Entity* entity, float elapsed)
{
	std::shared_ptr<ColliderComponent> collider = std::dynamic_pointer_cast<ColliderComponent>(entity->getComponent(ComponentID::COLLIDER));
	if (!collider) {
		std::cerr << "Missing Collider or Position component" << std::endl;
		return;
	}
	collider->draw(game->getWindow());
}
