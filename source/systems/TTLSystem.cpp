#include "../../include/systems/Systems.h"
#include "../../include/components/Components.h"
#include<iostream>
TTLsystem::TTLsystem()
{
	componentMask.turnOnBit(static_cast<unsigned int>(ComponentID::TTL));
}

void TTLsystem::update(Game* game, Entity* entity, float elapsed)
{
	std::shared_ptr<TTLComponent> ttl = std::dynamic_pointer_cast<TTLComponent>(entity->getComponent(ComponentID::TTL));
	if (ttl == nullptr) {
		std::cerr << "TTLComponent is null" << std::endl;
		return;
	}
	ttl->decrementTTL();
	if (ttl->getTTL() <= 0) {
		entity->deleteEntity();
	}
}
