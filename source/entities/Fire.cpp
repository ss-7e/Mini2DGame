#include "../../include/entities/Fire.h"
#include"../../include/components/Components.h"
#include "../../include/components/GraphicsComponent.h"
#include <iostream>

Fire::Fire() : Entity(EntityType::FIRE)
{
	ttl = std::make_shared<TTLComponent>(startTimeToLive);
	addComponent(ttl);

	velocity = std::make_shared<VelocityComponent>();
	addComponent(velocity);

}

Fire::~Fire()
{}
