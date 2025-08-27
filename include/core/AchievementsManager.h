#pragma once

#include <iostream>

class AchievementsManager
{
public:
    AchievementsManager(int totalPotions);

    void playerShouted();
    void potionCollected();

private:
    int shoutCount = 0;
    int potionsCollected = 0;
    int totalPotions = 0;
    bool shoutAchievementUnlocked = false;
    bool potionAchievementUnlocked = false;
};
