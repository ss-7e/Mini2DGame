#include "../../include/systems/Systems.h"
#include "../../include/utils/Rectangle.h"
#include "../../include/components/Components.h"
#include "../../include/graphics/Window.h"
#include "../../include/core/Game.h"
#include "../../include/entities/Player.h"
#include "../../include/entities/StaticEntities.h"
#include "../../include/components/HealthComponent.h"
#include<iostream>
ColliderSystem::ColliderSystem() 
{
	componentMask.turnOnBit(static_cast<unsigned int>(ComponentID::COLLIDER));
	componentMask.turnOnBit(static_cast<unsigned int>(ComponentID::POSITION));
}
void ColliderSystem::update(Game* game, Entity* entity, float elapsed)
{
	std::shared_ptr<ColliderComponent> collider = std::dynamic_pointer_cast<ColliderComponent>(entity->getComponent(ComponentID::COLLIDER));
	std::shared_ptr<PositionComponent> position = std::dynamic_pointer_cast<PositionComponent>(entity->getComponent(ComponentID::POSITION));
	if (!collider || !position) {
		std::cerr << "Missing Collider or Position component" << std::endl;
		return;
	}
	Vector2f pos = position.get()->getPos();
	Vector2f bboxSize = collider->getSize();
	// Update the bounding box position based on the entity's position
	Rectangle boundingBox = collider->getBoundingBox();
	boundingBox.setTopLeft(pos);
	boundingBox.setBottomRight({ pos.x + bboxSize.x, pos.y + bboxSize.y });
	collider->setBoundingBox(boundingBox);

	// Check for collisions with player
	std::shared_ptr<Player> player = game->getPlayer();
	if (!player) {
		std::cerr << "Player not found" << std::endl;
		return;
	}
	if (entity == player.get())
	{
		return;
	}
	if (player->collidesWith(*entity))
	{
		// IX.E (if there is an intesection) Write a switch statement that determines the type of the object (which you
		//      can retrieve with getEntityType()) we are colliding with. For each case, add a console print out that 
		//      says what are you colliding with.
		switch (entity->getEntityType()) {
		case EntityType::POTION: 
		{
			Potion* potion = dynamic_cast<Potion*>(entity);
			int healAmount = potion->getHealth();
			player->getHealthComp()->changeHealth(healAmount);

			std::cout << "Collide with potion. Restored " << healAmount
				<< " health. Player's health: " << player->getHealthComp()->getHealth() << std::endl;

			entity->deleteEntity();
			break;
		}
		case EntityType::LOG: 
		{
			const SpriteSheet* spriteSheet = dynamic_cast<SpriteSheetGraphicsComponent*>(player->getGraphicsComponent().get())->getSpriteSheet();
			if (spriteSheet) {
				AnimBase* currentAnim = spriteSheet->getCurrentAnim();
				if (currentAnim && currentAnim->isInAction() && currentAnim->getName() == "Attack") {
					if (currentAnim->getCurrentFrame() == 5)
					{
						Log* log = dynamic_cast<Log*>(entity);
						int woodAmount = log->getWood();
						player->getState()->addWood(woodAmount);
						log->deleteEntity();
						std::cout << "Chopped log. Collected " << player->getWoodCount() << " wood" << std::endl;
					}
				}
			}
			break;
		}
		}
	}


	//auto itCollision = entities.begin();
	//while (itCollision != entities.end())
	//{
	//	Entity* entity = itCollision->get();
	//	if (!entity || entity == player.get())
	//	{
	//		++itCollision;
	//		continue;
	//	}
	//	// IX.D: (Inside the loop) Once you have a different entity to player, retrieve it's bounding box
	//	//       and check if they intersect.
	////Rectangle entityBounds = entity->getBoundingBox();
	//	if (player->collidesWith(*entity))
	//	{
	//		// IX.E (if there is an intesection) Write a switch statement that determines the type of the object (which you
	//		//      can retrieve with getEntityType()) we are colliding with. For each case, add a console print out that 
	//		//      says what are you colliding with.
	//		switch (entity->getEntityType()) {
	//		case EntityType::POTION: {
	//			Potion* potion = dynamic_cast<Potion*>(entity);
	//			int healAmount = potion->getHealth();
	//			player->getHealthComp()->changeHealth(healAmount);

	//			std::cout << "Collide with potion. Restored " << healAmount
	//				<< " health. Player's health: " << player->getHealthComp()->getHealth() << std::endl;

	//			if (achievementsManager) {
	//				achievementsManager->potionCollected();
	//			}

	//			entity->deleteEntity();
	//			break;
	//		}
	//		case EntityType::LOG: {
	//			//std::cout << "Collide with log" << std::endl;
	//			const SpriteSheet* spriteSheet = dynamic_cast<SpriteSheetGraphicsComponent*>(player->getGraphicsComponent().get())->getSpriteSheet();
	//			if (spriteSheet) {
	//				AnimBase* currentAnim = spriteSheet->getCurrentAnim();
	//				if (currentAnim && currentAnim->isInAction() && currentAnim->getName() == "Attack") {
	//					if (currentAnim->getCurrentFrame() == 5)
	//					{
	//						Log* log = dynamic_cast<Log*>(entity);
	//						int woodAmount = log->getWood();
	//						player->getState()->addWood(woodAmount);
	//						log->deleteEntity();
	//						std::cout << "Chopped log. Collected " << player->getWoodCount() << " wood" << std::endl;
	//					}
	//				}
	//			}
	//			break;
	//		}
	//		}
	//	}
	//	++itCollision;
	//}
    
}