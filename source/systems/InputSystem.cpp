#include"../../include/systems/Systems.h"
#include "../../include/components/Components.h"
#include "../../include/core/InputHandler.h"
#include "../../include/core/Command.h"
#include<iostream>
InputSystem::InputSystem()
{
	componentMask.turnOnBit(static_cast<unsigned int>(ComponentID::PLAYERINPUT));
	componentMask.turnOnBit(static_cast<unsigned int>(ComponentID::VELOCITY));
}

void InputSystem::update(Game* game, Entity* entity, float elapsed)
{
	std::shared_ptr<InputComponent> input = std::dynamic_pointer_cast<InputComponent>(entity->getComponent(ComponentID::PLAYERINPUT));
	std::shared_ptr<VelocityComponent> velocity = std::dynamic_pointer_cast<VelocityComponent>(entity->getComponent(ComponentID::VELOCITY));
	if (input == nullptr) {
		std::cerr << "InputComponent is null" << std::endl;
		return;
	}
	if (velocity == nullptr) {
		std::cerr << "VelocityComponent is null" << std::endl;
		return;
	}
	velocity->setVelocity(0, 0);
	std::vector<std::shared_ptr<Command>> moveCommands = input->getPlayerInputHandler()->PlayerInput();
	for (const auto& commamd : moveCommands)
	{
		if (commamd) {
			commamd->execute(*game);
		}
	}
}
