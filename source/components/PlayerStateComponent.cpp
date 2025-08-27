#include"../../include/components/PlayerStateComponent.h"
#include"../../include/entities/Player.h"
#include"../../include/entities/Fire.h"
#include"../../include/core/Game.h"
#include"../../include/graphics/SpriteSheet.h"
#include"../../include/components/GraphicsComponent.h"


void PlayerLogicComponent::update(Entity* entity, Game* game, float elapsed)
{
	std::shared_ptr<Player> player = game->getPlayer();
	SpriteSheet* spriteSheet = static_cast<SpriteSheetGraphicsComponent*>(player->getGraphicsComponent().get())->getSpriteSheet();
	if (shouting) {
		spriteSheet->setAnimation("Shout", true, false);
	}
	else if (attacking) {
		spriteSheet->setAnimation("Attack", true, false);
	}
	else if (player->getVelocityComponent()->getVelocity().magnitude() > 0)
	{
		spriteSheet->setAnimation("Walk", true, true);
		if (player->getVelocityComponent()->getVelocity().x > 0) {
			spriteSheet->setSpriteDirection(Direction::Right);
		}
		else if (player->getVelocityComponent()->getVelocity().x < 0) {
			spriteSheet->setSpriteDirection(Direction::Left);
		}
	}
	else
	{
		spriteSheet->setAnimation("Idle", true, true);
	}
	if (shootCooldown > 0) { shootCooldown -= elapsed; }
	if (shouting && spriteSheet->getCurrentAnim()->isInAction() && woodCount >= shootingCost && shootCooldown <= 0)
	{
		std::cout << "fire!!";
		Bitmask fireMask = ArchetypeFire().getComponentSet();
		game->addEntity(createFire(player, game), fireMask);
		woodCount -= shootingCost;
		shootCooldown = shootCooldownTime;

		if (game->getAchievementsManager()) {
			game->getAchievementsManager()->playerShouted();
		}
	}

	if (!spriteSheet->getCurrentAnim()->isPlaying()) {
		attacking = false;
		shouting = false;
	}
}


std::shared_ptr<Fire> PlayerLogicComponent::createFire(std::shared_ptr<Player> player, Game* game) const
{
	auto fireEntity = game->getFirePool().createEntity();
	SpriteSheet* spriteSheet = static_cast<SpriteSheetGraphicsComponent*>(player->getGraphicsComponent().get())->getSpriteSheet();
	Vector2f pos{ player->getPosition().x + player->getTextureSize().x * 0.5f,  player->getPosition().y + player->getTextureSize().y * 0.5f};
	fireEntity->init("img/fire.png", std::make_shared <SpriteGraphicsComponent>(1.0f));
	fireEntity->setPosition(pos.x, pos.y);
	Vector2f vel(fireSpeed, 0.f);
	if (spriteSheet->getSpriteDirection() == Direction::Left) vel.x = vel.x * -1.0f;
	fireEntity->getVelocityComponent()->setVelocity(vel);
	return std::shared_ptr<Fire>(fireEntity, [&pool = game->getFirePool()](Fire* p) {
		pool.destroyEntity(p);
	});
}
