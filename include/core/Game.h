#pragma once
#include "../graphics/Window.h"
#include "../entities/Player.h"
#include "../systems/Systems.h"
#include "../core/Board.h"
#include "../core/InputHandler.h"
#include "../core/Command.h"
#include<iostream>
#include <memory> 
#include "../core/AchievementsManager.h"
#include"../entities/EntityPool.h"

class InputHandler;
class Archetype;

enum ecsType
{
	BigArrayMode,
	ArchetypeMode,
	PackedArrayMode
};
class Game
{
public:
	ecsType gameEcsType;

	const int spriteWH = 50;
	const float tileScale = 2.0f;
	const float itemScale = 1.0f;

	Game();
	~Game();

	void init(std::vector<std::string> lines);
	void addEntity(std::shared_ptr<Entity> newEntity, Bitmask archeMask);
	//void addEntity(std::shared_ptr<Entity> newEntity);

	void buildBoard(size_t width, size_t height);
	void initWindow(size_t width, size_t height);

	void handleInput();
	void update(float elapsed);
	void render(float elapsed);
	Window* getWindow() { return &window; }

	sf::Time getElapsed() const;
	void setFPS(int FPS);
	void togglePause() { paused = !paused; }
	bool isPaused() const { return paused; }

	//  IV.A (2/2) Write a function that returns the shared pointer of the player of the game.
	std::shared_ptr<Player> getPlayer() {
		return player;
	}
	EntityID getIDCounter() const;
	std::shared_ptr<Entity> getEntity(unsigned int idx);
	std::vector<std::shared_ptr<Entity>> getEntities() { return entities; }

	template <typename T>
	std::shared_ptr<T> buildEntityAt(const std::string& filename, int col, int row, EntityPool<T, 30>& pool);

	void bigArray(float elapsed, std::vector<std::shared_ptr<System>> systems);
	void archtypeUpdate(float elapsed, std::vector<std::shared_ptr<System>> systems);
	void PackedArrayeUpdate(float elapsed, std::vector<std::shared_ptr<System>> systems);


	std::shared_ptr<AchievementsManager> getAchievementsManager() const { return achievementsManager; }
	
	EntityPool<Fire, 30>& getFirePool() { return firePool; }

private:

	Window window;
	bool paused;
	bool useDebug;

	sf::Clock gameClock;
	sf::Time elapsed;

	// II.A Declare a unique pointer of type Board 
	std::unique_ptr<Board> board;

	// III.D Declare a vector from the standard template library that 
	//       contains shared pointers to Entity classes. Recommended name: entities.
	std::vector<std::shared_ptr<Entity>> entities;

	// III.E Declare a variable of type EntityID (which is declared in Entity.h). This variable will
	//       be incremented by one every time an entity is added to the game.
	EntityID entityCount;

	
	// IV.A (1/2) Declare a pointer to a player object. The pointer must be shared pointer from the standard library.
	std::shared_ptr<Player> player;

	// V.A Declare a unique pointer to an Input Handler object for this class.
	std::unique_ptr<InputHandler> inputHandler;

	std::vector<std::shared_ptr<System>> logicSystems;
	std::vector<std::shared_ptr<System>> graphicSystems;

	std::shared_ptr<AchievementsManager> achievementsManager;

	std::vector<std::shared_ptr<Archetype>> archetypes;

	EntityPool<Log, 30> logsPool;
	EntityPool<Potion, 30> potionsPool;
	EntityPool<Fire, 30> firePool;


};

