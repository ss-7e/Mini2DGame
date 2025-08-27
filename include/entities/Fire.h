#pragma once
#include "Entity.h"
#include<memory>

class VelocityComponent;

class Fire : public Entity
{
public:
	const int startTimeToLive = 150; //frames

	Fire();
	~Fire();
	
	std::shared_ptr<VelocityComponent> getVelocityComponent() override { return velocity; }

private:
	std::shared_ptr<TTLComponent> ttl;
	std::shared_ptr<VelocityComponent> velocity;
};

