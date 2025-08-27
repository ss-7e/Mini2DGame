#pragma once
#include"../utils/Vector2.h"
#include<memory>

//forward declarations
class PlayerInputHandler;

enum ComponentID
{
	UNDEFINED = -1,
	PLAYERINPUT = 0,
	POSITION = 1,
	VELOCITY = 2,
	HEALTH = 3,
	COLLIDER = 4,
	GRAPHICS = 5,
	LOGIC = 6,
	TTL = 7,
};

class Component
{
public:
	virtual ComponentID getID() const = 0;
};

class InputComponent : public Component
{
public:
	InputComponent();
	ComponentID getID() const override { return ComponentID::PLAYERINPUT; }
	std::shared_ptr<PlayerInputHandler> getPlayerInputHandler() { return playerInputHandler; }
private:
	std::shared_ptr<PlayerInputHandler> playerInputHandler;
};

class VelocityComponent : public Component
{
private:
	Vector2f velocity;
	float speed;
public:
	ComponentID getID() const override { return ComponentID::VELOCITY; }
	VelocityComponent(float speed = 1.f) 
		: speed{ speed } 
	{

	};
	void setVelocity(float x, float y) { velocity = Vector2f(x, y); }
	void setVelocity(Vector2f vel) { velocity = vel; }
	void setVelocityX(float x) { velocity.x = x; }
	void setVelocityY(float y) { velocity.y = y; }
	Vector2f getVelocity() const { return velocity; }
	float getSpeed() const { return speed; }
};

class PositionComponent : public Component
{	
public:
	ComponentID getID()const override { return ComponentID::POSITION; }
	PositionComponent(float x, float y) : position{ Vector2f(x, y) } {}
	Vector2f getPos() { return position; }
	void setPos(float x, float y) { position = Vector2f(x, y); }
	void setPos(Vector2f pos) { position = pos; }
private:
	Vector2f position;
};

class TTLComponent : public Component
{
public:
	TTLComponent(int ttl) : ttl(ttl) {}
	ComponentID getID() const override { return ComponentID::TTL; }
	int getTTL() const { return ttl; }
	//decrease ttl by 1
	void decrementTTL() { if (ttl > 0) ttl--; }
private:
	//time to live, delete onwer when 0;
	int ttl;
};



