#include "../../include/core/AchievementsManager.h"

AchievementsManager::AchievementsManager(int totalPotions)
    : totalPotions(totalPotions)
{
}

void AchievementsManager::playerShouted()
{
    if (shoutAchievementUnlocked) return;

    shoutCount++;
    if (shoutCount >= 5) {
        shoutAchievementUnlocked = true;
        std::cout << "Achievement unlocked: Shouted 5 times!" << std::endl;
    }
}

void AchievementsManager::potionCollected()
{
    if (potionAchievementUnlocked) return;

    potionsCollected++;
    std::cout << "[Debug] Potion collected (" << potionsCollected << "/" << totalPotions << ")" << std::endl;
    if (potionsCollected >= totalPotions && totalPotions > 0) {
        potionAchievementUnlocked = true;
        std::cout << "Achievement unlocked: Collected all potions!" << std::endl;
    }
}
