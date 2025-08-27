#include "../../include/systems/Systems.h"
#include "../../include/components/Components.h"
#include<iostream>
MovementSystem::MovementSystem()
{
	componentMask.turnOnBit(static_cast<unsigned int>(ComponentID::VELOCITY));
	componentMask.turnOnBit(static_cast<unsigned int>(ComponentID::POSITION));
}
void MovementSystem::update(Game* game, Entity* entity, float elapsed)
{
	std::shared_ptr<VelocityComponent> velocity = std::dynamic_pointer_cast<VelocityComponent>(entity->getComponent(ComponentID::VELOCITY));
	std::shared_ptr<PositionComponent> position = std::dynamic_pointer_cast<PositionComponent>(entity->getComponent(ComponentID::POSITION));
	if (velocity == nullptr) {
		std::cerr << "VelocityComponent is null" << std::endl;
		return;
	}
	if (position == nullptr) {
		std::cerr << "PositionComponent is null" << std::endl;
		return;
	}
	Vector2f pos = position->getPos();
	pos = pos + velocity->getVelocity() * velocity->getSpeed() * elapsed;
	position->setPos(pos);
}
