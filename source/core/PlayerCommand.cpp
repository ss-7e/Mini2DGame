#include "../../include/core/Command.h"
#include"../../include/components/PlayerStateComponent.h"
#include<memory>

void MoveRightCommand::execute(Game& game) 
{
	game.getPlayer()->getVelocityComponent()->setVelocityX(1.0f);
}

void MoveLeftCommand::execute(Game& game)
{
	game.getPlayer()->getVelocityComponent()->setVelocityX(-1.0f);
}

void MoveUpCommand::execute(Game& game) 
{
	game.getPlayer()->getVelocityComponent()->setVelocityY(-1.0f);
}
void MoveDownCommand::execute(Game& game)
{
	game.getPlayer()->getVelocityComponent()->setVelocityY(1.0f);
}
void AttackCommand::execute(Game& game)
{
	if (std::shared_ptr<PlayerLogicComponent> playerState = game.getPlayer()->getState()) {  
		if (!playerState->isAttacking()) {  
			playerState->setAttacking(true);
		}
	}
}
void ShoutCommand::execute(Game& game)
{
	if (std::shared_ptr<PlayerLogicComponent> playerState = game.getPlayer()->getState()) {
		if (!playerState->isShouting()) {
			playerState->setShouting(true);
		}
	}
}