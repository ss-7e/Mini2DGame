#include "../../include/entities/Entity.h"
#include "../../include/graphics/Window.h"
#include"../../include/components/GraphicsComponent.h"
#include"../../include/components/Components.h"
#include"../../include/utils/Bitmask.h"
#include"../../include/components/Archetype.h"
#include <iostream>


Entity::Entity() :
	id(0),
	type(EntityType::UNDEFINED),
	// X.B (1/2) Add the initialization the deleted flag to false
	deleted(false)
{
	addComponent(std::make_shared<PositionComponent>(0.0f, 0.0f));
	position = std::dynamic_pointer_cast<PositionComponent>(getComponent(ComponentID::POSITION));
	archetype = std::make_shared<ArchetypeObject>();
}

Entity::Entity(EntityType et) : 
	id(0),
	type (et),
	// X.B (2/2) Add the initialization the deleted flag to false
	deleted(false)
{
	addComponent(std::make_shared<PositionComponent>(0.0f, 0.0f));
	position = std::dynamic_pointer_cast<PositionComponent>(getComponent(ComponentID::POSITION));
	archetype = std::make_shared<ArchetypeObject>();
}

Entity::~Entity()
{

}


void Entity::init(const std::string& SpriteFile, std::shared_ptr <GraphicsComponent> gc)
{
	spriteComponent = gc;
	spriteComponent->init(SpriteFile);
	spriteComponent->setPosition(position->getPos().x, position->getPos().y);
	addComponent(spriteComponent);
}

void Entity::setPosition(float x, float y)
{
	std::shared_ptr<PositionComponent> pos = std::dynamic_pointer_cast<PositionComponent>(getComponent(ComponentID::POSITION));
	pos->setPos(x, y);
}

const Vector2f& Entity::getPosition() const
{
	return position->getPos();
}


const sf::Vector2f& Entity::getSpriteScale() const
{
	return spriteComponent->getSpriteScale();
}

sf::Vector2i Entity::getTextureSize() const
{
	return spriteComponent->getTextureSize();
}

void Entity::addComponent(std::shared_ptr<Component> c)
{
	ComponentID id = c->getID();
	componentMap.insert(std::make_pair(id, c));
	componentSet.turnOnBit(static_cast<unsigned int>(id));
}

bool Entity::hasComponent(Bitmask mask) const
{
	return componentSet.contains(mask);
}

std::shared_ptr<Component> Entity::getComponent(ComponentID id)  
{  
   auto it = componentMap.find(id);  
   if (it != componentMap.end())  
   {  
       return it->second; 
   }  
   return nullptr; 
}
