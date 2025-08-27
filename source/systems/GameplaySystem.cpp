#include "../../include/systems/Systems.h"
#include "../../include/components/Components.h"
#include "../../include/components/PlayerStateComponent.h"
#include <iostream>

GameplaySystem::GameplaySystem() {
	componentMask.turnOnBit(static_cast<unsigned int>(ComponentID::LOGIC));
}

void GameplaySystem::update(Game* game, Entity* entity, float elapsed)
{
	std::shared_ptr<LogicComponent> playerStateComp = std::dynamic_pointer_cast<LogicComponent> (entity->getComponent(ComponentID::LOGIC));
	if (playerStateComp == nullptr) {
		std::cerr << "playerStateComponent is null" << std::endl;
		return;
	}
	playerStateComp->update(entity, game, elapsed);
}

