#pragma once
#include"Components.h"
#include <memory>


class Entity;
class Game;
class Fire;
class Player;


class LogicComponent: public Component
{
public:
	ComponentID getID() const override { return ComponentID::LOGIC; }
	virtual void update(Entity* entity, Game* game, float elapsed) = 0;
	virtual ~LogicComponent() = default;
};

class PlayerLogicComponent : public LogicComponent
{
public:
	PlayerLogicComponent() {}
	~PlayerLogicComponent() {}
	void update(Entity* entity, Game* game, float elapsed) override;
	bool isAttacking() const { return attacking; }
	void setAttacking(bool at) { attacking = at; }

	bool isShouting() const { return shouting; }
	void setShouting(bool sh) { shouting = sh; }
	int getWoodCount() const { return woodCount; }
	void addWood(int amount) { woodCount += amount; }
private:

	const int startingHealth = 60;
	const int maxHealth = 100;
	const int maxWood = 100;
	const int shootingCost = 20;
	const float fireSpeed = 200.f;
	const float shootCooldownTime = 3.f; //in seconds


	bool attacking = false;
	bool shouting = false;
	float shootCooldown = 0;
	int woodCount = 0;	

	std::shared_ptr<Fire> createFire(std::shared_ptr<Player> player, Game* game) const;
};