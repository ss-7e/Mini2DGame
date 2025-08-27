#pragma once
#include "Entity.h"
#include <memory>
#include <iostream>
#include"../components/PlayerStateComponent.h"


// VI.A (2/2): Add a forward declaration to the class PlayerInputHandler
class PlayerInputHandler;
class Fire;
class InputComponent;
class VelocityComponent;
class ColliderComponent;
class HealthComponent;
class LogicComponent;
class PlayerLogicComponent;

class Player : public Entity
{
public:

	const float playerSpeed = 100.f;
	const int startingHealth = 60;
	const int maxHealth = 100;
	const int maxWood = 100;

	Player();
	~Player();

	void init(const std::string& textureFile, std::shared_ptr <GraphicsComponent> gc) override;

	bool isAttacking() const { return attacking; }
	void setAttacking(bool at) { attacking = at; }

	bool isShouting() const { return shouting; }
	void setShouting(bool sh) { shouting = sh; }

	std::shared_ptr<HealthComponent> getHealthComp() { return playerHealth; }
	std::shared_ptr<VelocityComponent> getVelocityComponent() override { return velocity; }
	std::shared_ptr<ColliderComponent> getCollider() override { return collider; }
	std::shared_ptr<PlayerLogicComponent> getState() { return state; }
	int getWoodCount() const { return state->getWoodCount(); }

	void positionSprite(int row, int col, int spriteWH, float tileScale);

	bool collidesWith(Entity& other);
private:

	
	bool attacking = false;
	bool shouting = false;
	int woodCount = 0;
	float shootCooldown;

	// VI.A (1/2): Declare a unique pointer to a player input handler.
	//std::unique_ptr<PlayerInputHandler> playerInputHandler;
	std::shared_ptr<InputComponent>input;

	std::shared_ptr<HealthComponent> playerHealth;
	std::shared_ptr<VelocityComponent> velocity;
	std::shared_ptr<ColliderComponent> collider;
	std::shared_ptr<PlayerLogicComponent> state;

};

