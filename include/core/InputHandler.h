#pragma once
#include<iostream>
#include <memory> 
#include <vector>
#include"../../include/graphics/Window.h"
class Command;

enum class InputMode {
	WASD,
	ArrowKeys
};

class InputHandler
{
public:
	InputHandler();
	std::shared_ptr<Command> HandleInput();
private:
	bool pressingPause = false;
	std::shared_ptr<Command> pauseCommand;
};

class PlayerInputHandler 
{
public:
	PlayerInputHandler();
	std::vector<std::shared_ptr<Command>>& PlayerInput();
private:
	std::vector<std::shared_ptr<Command>> commands;
	std::shared_ptr<Command> moveRightCommand;
	std::shared_ptr<Command> moveLeftCommand;
	std::shared_ptr<Command> moveUpCommand;
	std::shared_ptr<Command> moveDownCommand;
	std::shared_ptr<Command> attackCommand;
	std::shared_ptr<Command> shoutCommand;

	InputMode currentInputMode = InputMode::WASD; 
	bool pressingSwitchKey = false;              
};

