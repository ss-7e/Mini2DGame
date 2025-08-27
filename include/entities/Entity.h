#pragma once
#include "../graphics/Window.h"
#include "../graphics/SpriteSheet.h"
#include "../utils/Rectangle.h"
#include "../utils/Bitmask.h"
#include "../../include/components/ColliderComponent.h"
#include "../components/Components.h"

#include <memory>

using EntityID = unsigned int;
enum class EntityType
{
	UNDEFINED = -1,
	PLAYER = 0,
	POTION = 1,
	LOG = 2,
	FIRE = 3
};

class Game; //forward declaration
class PositionComponent;
class GraphicsComponent;
class ColliderComponent;
class LogicComponent;
class Archetype;

class Entity
{
public:

	//Constructors and Desctrutors
	Entity();
	Entity(EntityType et);
	~Entity();

	//Init and update functions
	virtual void init(const std::string& spriteSheetFile, std::shared_ptr <GraphicsComponent> gc);

	void update(float elapsed) {}

	//Getters and Setters
	void setID(EntityID entId) { id = entId; }
	EntityID getID() const { return id; }
	void setPosition(float x, float y);
	const Vector2f& getPosition() const;
	//const Rectangle& getBoundingBox() const { return boundingBox; };
	const sf::Vector2f& getSpriteScale() const;
	sf::Vector2i getTextureSize() const;
	EntityType getEntityType() const { return type; }

	//ECS
	Bitmask getComponentSet() const { return componentSet; }
	void addComponent(std::shared_ptr<Component> c);
	bool hasComponent(Bitmask mask) const;

	std::map<ComponentID, std::shared_ptr<Component>> componentMap;
	std::shared_ptr<Component> getComponent(ComponentID id);

	virtual std::shared_ptr<VelocityComponent> getVelocityComponent() { return nullptr; }
	virtual std::shared_ptr<GraphicsComponent> getGraphicsComponent() { return spriteComponent; }
	virtual std::shared_ptr<ColliderComponent> getCollider() { return nullptr; }
	

	// X.C  Add two helper functions. One that returns the value of the deleted flag, another one that 
	//      "deletes" the entity by setting this flag to true. (Q: one of this functions should be "const", which one?).
	bool isDelete() const { return deleted; }
	void setEntity(bool inUse) { deleted = !inUse; } 
	void deleteEntity() { deleted = true; }

	Entity* getNext() const { return next; }
	void setNext(Entity* n) { next = n; }
protected:

	EntityType type;
	EntityID id;

	Bitmask componentSet;

	//Position and velocity
	std::shared_ptr<PositionComponent> position;

	//Graphics
	std::shared_ptr<GraphicsComponent> spriteComponent;

	std::shared_ptr<Archetype> archetype;
	// X.A Add a bool member variable "deleted" to this class.
	bool deleted;
private:
	Entity* next;
};