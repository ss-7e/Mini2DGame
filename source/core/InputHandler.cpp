#include "../../include/core/InputHandler.h"
#include "../../include/core/Command.h"
#include"../../include/graphics/Window.h"
#include <windows.h>
#include <iostream>
InputHandler::InputHandler() : pauseCommand{ std::make_shared<PauseCommand>() }
{

}

std::shared_ptr<Command> InputHandler::HandleInput()
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape) && !pressingPause) {
		pressingPause = true;
		return pauseCommand;
	}
	else if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
		pressingPause = false;
	}
	return nullptr;
}

PlayerInputHandler::PlayerInputHandler() :
	moveRightCommand(std::make_shared<MoveRightCommand>()),
	moveLeftCommand(std::make_shared<MoveLeftCommand>()),
	moveUpCommand(std::make_shared<MoveUpCommand>()),
	moveDownCommand(std::make_shared<MoveDownCommand>()),
	attackCommand(std::make_shared<AttackCommand>()),
	shoutCommand(std::make_shared<ShoutCommand>())
{

}

std::vector<std::shared_ptr<Command>>& PlayerInputHandler::PlayerInput()
{
	commands.clear();
	// Check if the Enter key is pressed to switch the input mode
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && !pressingSwitchKey) {
		pressingSwitchKey = true;
		if (currentInputMode == InputMode::WASD) {
			currentInputMode = InputMode::ArrowKeys;
			std::cout << "Switched to Arrow Keys input mode" << std::endl;
		}
		else {
			currentInputMode = InputMode::WASD;
			std::cout << "Switched to WASD input mode" << std::endl;
		}
	}
	else if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) {
		pressingSwitchKey = false;
	}
	if (currentInputMode == InputMode::WASD) {
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {		// "W"
			commands.push_back(moveUpCommand);
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {		// "A"
			commands.push_back(moveLeftCommand);
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {		// "S"
			commands.push_back(moveDownCommand);
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {		// "D"
			commands.push_back(moveRightCommand);
		}
	}
	else if(currentInputMode == InputMode::ArrowKeys)
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
			commands.push_back(moveUpCommand);
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
			commands.push_back(moveLeftCommand);
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
			commands.push_back(moveDownCommand);
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
			commands.push_back(moveRightCommand);
		}
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
		commands.push_back(attackCommand);      // "Space" to chope wood
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift)) {
		commands.push_back(shoutCommand);       //  "LShift" to shout and fire
	}
	return commands;
}