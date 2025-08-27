#include "../../include/systems/Systems.h"
#include "../../include/components/Components.h"
#include "../../include/components/GraphicsComponent.h"
#include "../../include/core/Game.h"
#include <iostream>

GraphicsSystem::GraphicsSystem() {
    componentMask.turnOnBit(static_cast<unsigned int>(ComponentID::GRAPHICS));
    componentMask.turnOnBit(static_cast<unsigned int>(ComponentID::POSITION));
}

void GraphicsSystem::update(Game* game, Entity* entity, float elapsed) {
    std::shared_ptr<GraphicsComponent> graphics = std::dynamic_pointer_cast<GraphicsComponent>(entity->getComponent(ComponentID::GRAPHICS));
    std::shared_ptr<PositionComponent> position = std::dynamic_pointer_cast<PositionComponent>(entity->getComponent(ComponentID::POSITION));
    if (!graphics) {
        std::cerr << "GraphicsComponent missing!" << std::endl;
        return;
    }
    Vector2f pos = position->getPos();
    graphics->setPosition(pos.x, pos.y);

    graphics->update(*entity, elapsed);

    graphics->draw(game->getWindow());
}
