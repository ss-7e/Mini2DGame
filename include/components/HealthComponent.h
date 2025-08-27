#pragma once
#include <algorithm>

class HealthComponent {
protected:
	int currentHealth;
	int maxHealth;
public:
	HealthComponent(int startHealth, int maxHealth):currentHealth(startHealth), maxHealth(maxHealth) { ; }
	int getHealth() const { return currentHealth; }
	void changeHealth(int delHealth) { currentHealth = std::clamp(currentHealth + delHealth, 0, maxHealth); }
};