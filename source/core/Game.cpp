#include "../../include/core/Game.h"
#include "../../include/core/InputHandler.h"
#include "../../include/core/Command.h"
#include "../../include/entities/Fire.h"
#include "../../include/entities/StaticEntities.h"
#include "../../include/components/GraphicsComponent.h"
#include "../../include/components/HealthComponent.h"
#include "../../include/components/Archetype.h"
#include <iostream>
#include "../../include/core/Tile.h"
// III.F Add the initialization (to 0) of the entity counter to the initalizers list of this constructor
Game::Game() : 
	paused(false), entityCount(0), useDebug(true), gameEcsType(ecsType::PackedArrayMode),
	logsPool(true), potionsPool(true),
	firePool(false)
{
	// V.B: Create the unique pointer to the Input Handler object.
	inputHandler = std::make_unique<InputHandler>();
	logicSystems.push_back(std::make_shared<TTLsystem>());
	logicSystems.push_back(std::make_shared<InputSystem>());
	logicSystems.push_back(std::make_shared<MovementSystem>());
	logicSystems.push_back(std::make_shared<ColliderSystem>());
	logicSystems.push_back(std::make_shared<GameplaySystem>());
	graphicSystems.push_back(std::make_shared<GraphicsSystem>());
	if(useDebug)
	{
		graphicSystems.push_back(std::make_shared<PrintDebugSystem>());
	}
}

Game::~Game()
{
}

template <typename T>
std::shared_ptr<T> Game::buildEntityAt(const std::string& filename, int col, int row, EntityPool<T, 30>& pool)
{
	T* ent = pool.createEntity();
	float x = col * spriteWH * tileScale;
	float y = row * spriteWH * tileScale;
	float cntrFactor = (tileScale - itemScale) * spriteWH * 0.5f;

	ent->setPosition(x + cntrFactor, y + cntrFactor);
	ent->init(filename, std::make_shared <SpriteGraphicsComponent>(itemScale));
	
	return std::shared_ptr<T>(ent, [&pool](T* p) {            
		pool.destroyEntity(p); 
	});
}

void Game::buildBoard(size_t width, size_t height)
{
	board = std::make_unique<Board>(width, height);
	board->InitTileTextures();
}

void Game::initWindow(size_t width, size_t height)
{
	int wdt = static_cast<int>(width * spriteWH * tileScale);
	int hgt = static_cast<int>(height * spriteWH * tileScale);
	window.setSize(sf::Vector2u(wdt, hgt));
	window.redraw();
}

void Game::init(std::vector<std::string> lines)
{

	// init ECS type
	switch (gameEcsType)
	{
	case ecsType::ArchetypeMode:
		archetypes.push_back(std::make_shared<ArchetypeObject>());
		archetypes.push_back(std::make_shared<ArchetypeFire>());
		archetypes.push_back(std::make_shared<ArchetypePlayer>());
		break;
	case ecsType::BigArrayMode:
		break;
	case ecsType::PackedArrayMode:
		for (std::shared_ptr<System> system : logicSystems)
		{
			system->InitPackedArray(40);
		}
		for (std::shared_ptr<System> system : graphicSystems)
		{
			system->InitPackedArray(40);
		}
		break;
	}


	int potionCount = 0;

	// Make sure that the vector of lines is not emtpy. h is the number of lines (height of the level)
	size_t h = lines.size() - 1;
	if (h < 0)
		throw std::exception("No data in level file");
	size_t w = -1;

	// Load the font for the window and set its title
	window.loadFont("font/AmaticSC-Regular.ttf");
	window.setTitle("Mini-Game");
	
	auto it = lines.cbegin();
	int row = 0;
	while (it != lines.cend())
	{
		int col = 0;

		// First iteration: we determine the width of the level (w) by the number of symbols in the first line.
		if(w == -1)
		{
			//The size of the window must be equal to the number of tiles it has, factoring their dimensions.
			w = it->size();
			buildBoard(w, h);
			initWindow(w, h);		
		}
		
		std::string::const_iterator is = it->cbegin();
		while (is != it->cend())
		{
			switch (*is)
			{
			case '.':
			{
				board->addTile(col, row, tileScale, TileType::CORRIDOR);

				break;
			}
			case 'w':
			{
				// II.C (2/5) Use the function addTile from Board to add a WALL tile to this position.
				board->addTile(col, row, tileScale, TileType::WALL);
				break;
			}
			case 'x':
			{

				auto ent = this->buildEntityAt<Log>("img/log.png", col, row, logsPool);

				Bitmask archeMask = ArchetypeObject().getComponentSet();
				addEntity(ent, archeMask);

				board->addTile(col, row, tileScale, TileType::CORRIDOR);
				break;
			}
			case 'p':
			{
				auto ent = this->buildEntityAt<Potion>("img/potion.png", col, row, potionsPool);

				Bitmask archeMask = ArchetypeObject().getComponentSet();
				addEntity(ent, archeMask);
				
				potionCount++;
				board->addTile(col, row, tileScale, TileType::CORRIDOR);
				break;
			}
			case '*':
				{

				// IV.B (1/4): Create the player shared pointer.
				player = std::make_shared<Player>();
				// IV.B (2/4): Call the function that initializes the Sprite Sheet with a single parameter, a const std::string& filename.
				//			   This string should be "img/DwarfSpriteSheet_data.txt"
				//player->initSpriteSheet("img/DwarfSpriteSheet_data.txt");
				player->init("img/DwarfSpriteSheet_data.txt", std::make_shared<SpriteSheetGraphicsComponent>());
				// IV.B (3/4): Call the function that positions the sprite of the player in the board (Player::positionSprite). 
				//			   Parameters are the row and column where this object goes in the board, the sprite width and height (const int Game::spriteWH) 
				//			   and the scale for the tiles (const float Game::tileScale)
				player->positionSprite(row, col, spriteWH, tileScale);
				// IV.B (4/4): Call our function to add an entity to a game passing the player that has just been created.
				Bitmask archeMask = ArchetypePlayer().getComponentSet();
				addEntity(player, archeMask);

				//By default, entities stand on corridors:
				// II.C (5/5) Use the function addTile from Board to add a CORRIDOR tile to this position.
				board->addTile(col, row, tileScale, TileType::CORRIDOR);
				break;
				}
			}

			col++; is++;
		}
		row++; it++;
	}


	achievementsManager = std::make_shared<AchievementsManager>(potionCount);
}

void Game::addEntity(std::shared_ptr<Entity> newEntity, Bitmask componentMask)
{
	entityCount++;
	newEntity->setID(entityCount);
	entities.push_back(newEntity);
	if (gameEcsType == ecsType::ArchetypeMode)
	{
		for (std::shared_ptr<Archetype> archetype : archetypes)
		{
			if (archetype->getComponentSet().match(componentMask))
			{
				archetype->addEntity(newEntity);
				break;
			}
		}
	}
	else if (gameEcsType == ecsType::PackedArrayMode)
	{
		for (std::shared_ptr<System> system : logicSystems)
		{
			if (system->validate(newEntity.get()))
			{
				system->addEntity(newEntity);
			}
		}
		for (std::shared_ptr<System> system : graphicSystems)
		{
			if (system->validate(newEntity.get()))
			{
				system->addEntity(newEntity);
			}
		}
	}

}

void Game::handleInput()
{
	// V.C: Call the fucntion that handles the input for the game and retrieve the command returned in a variable.
	//      Then, call the "execute" method of the returned object to run this command.
	std::shared_ptr<Command> command = inputHandler->HandleInput();
	if (command) {
		command->execute(*this);
	}
}


void Game::update(float elapsed)
{
	// V.E Only update the game entities if the game is not paused.
	if (!paused) 
	{
		switch (gameEcsType)
		{
		case BigArrayMode:
			bigArray(elapsed, logicSystems);
			break;
		case ArchetypeMode:
			archtypeUpdate(elapsed, logicSystems);
			break;
		case PackedArrayMode:
			PackedArrayeUpdate(elapsed, logicSystems);
			break;
		}
		
		auto entity = entities.begin();
		while (entity != entities.end()) {
			if (entity->get()->isDelete()) {
				entity = entities.erase(entity);
				continue;
			}
			++entity;
		}
	}

	//Update the window for refreshing the graphics (leave this OUTSIDE the !paused block)
	window.update();
}

void Game::render(float elapsed)
{
	//Empty the screen
	window.beginDraw();

	// II.D Call the draw method of the board object passing a pointer to the window.
	board->draw(&window);

	// III.J Draw all units. Write a loop that iterates over all entities in this class's vector
	//       and calls the "draw" method in the entities.
	switch (gameEcsType)
	{	
	case BigArrayMode:
		bigArray(elapsed, graphicSystems);
		break;
	case ArchetypeMode:
		archtypeUpdate(elapsed, graphicSystems);
		break;
	case PackedArrayMode:
		PackedArrayeUpdate(elapsed, graphicSystems);
		break;
	}
	
	//Draw FPS
	window.drawGUI(*this);

	//Close up for this frame.
	window.endDraw();
}


sf::Time Game::getElapsed() const { return gameClock.getElapsedTime(); }


void Game::setFPS(int FPS)
{
	std::string text("FPS: " + std::to_string(FPS));
	window.getFPSText().setString(text);
}

// III.G Return the current ID counter.
EntityID Game::getIDCounter() const
{
	return entityCount;  
}

std::shared_ptr<Entity> Game::getEntity(unsigned int idx)
{
	// III.H Return the pointer to the entity which is in position "idx" of the vector.
	//       You must verify that the index is within the bounds of the vector.
	if (idx < 0 || idx >=  entities.size()) {
		throw std::out_of_range("Index: " + std::to_string(idx) + " is out of bounds! Index range:" 
			+ std::to_string(entities.size()));
		//return nullptr;
	}
	return entities[idx];
}

void Game::bigArray(float elapsed, std::vector<std::shared_ptr<System>> systems)
{
	for (std::shared_ptr<System> system : systems)
	{
		for (std::shared_ptr<Entity> entity : entities)
		{
			if (entities.empty())
				break;
			if (system->validate(entity.get()))
			{
				system->update(this, entity.get(), elapsed);
			}
		}
	}
}

void Game::archtypeUpdate(float elapsed, std::vector<std::shared_ptr<System>> systems)
{
	for (std::shared_ptr<System> system : systems)
	{
		for (std::shared_ptr<Archetype> archetype : archetypes)
		{
			if (system->validate(archetype.get()))
			{
				for (std::shared_ptr<Entity> entity : archetype->getEntities())
				{
					system->update(this, entity.get(), elapsed);
				}
			}
		}
	}
	auto itArchetype = archetypes.begin();
	while (itArchetype != archetypes.end()) {
		auto& entities = (*itArchetype)->getEntities();
		auto entity = entities.begin();
		while (entity != entities.end()) {
			if (entity->get()->isDelete()) {
				entity = entities.erase(entity);
				continue;
			}
			++entity;
		}
		++itArchetype;
	}
}

void Game::PackedArrayeUpdate(float elapsed, std::vector<std::shared_ptr<System>> systems)
{
	for (std::shared_ptr<System> system : systems)
	{
		for (std::shared_ptr<Entity> entity : system->getPackedArray().getEntities())
		{
			system->update(this, entity.get(), elapsed);
		}
	}
	for (std::shared_ptr<System> system : systems)
	{
		for (std::shared_ptr<Entity> entity : system->getPackedArray().getEntities())
		{
			if (entity->isDelete())
				system->getPackedArray().removeEntity(entity);
		}
	}
}


