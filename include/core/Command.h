#pragma once
#include "Game.h"

class Command
{
public:
	virtual void execute(Game& game) = 0;
	virtual ~Command() {};

};

class PauseCommand : public Command 
{
	virtual void execute(Game& game);
};

class MoveRightCommand : public Command 
{
	virtual void execute(Game& game);
};

class MoveLeftCommand : public Command
{
	virtual void execute(Game& game);
};

class MoveUpCommand : public Command
{
	virtual void execute(Game& game);
};

class MoveDownCommand : public Command
{
	virtual void execute(Game& game);
};

class AttackCommand : public Command 
{
	virtual void execute(Game& game);
};

class ShoutCommand : public Command
{
	virtual void execute(Game& game);
};