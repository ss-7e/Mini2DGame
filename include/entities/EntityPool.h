// EntityPool.h
#pragma once
#include "Entity.h"
#include"Fire.h"
#include"StaticEntities.h"
#include <cassert>

template<typename T, size_t PoolSize>
class EntityPool {
	static_assert(std::is_base_of<Entity, T>::value, "T must inherit from Entity");
public:
	EntityPool(bool inUse) 
	{
		for (size_t i = 0; i < PoolSize - 1; ++i) {
			Entity* e = reinterpret_cast<Entity*>(&entities[i]);
			e->setNext(reinterpret_cast<Entity*>(&entities[i + 1]));
		}
		Entity* last = reinterpret_cast<Entity*>(&entities[PoolSize - 1]);
		last->setNext(nullptr);
		firstAvailable = reinterpret_cast<Entity*>(&entities[0]);
	}


	T* createEntity() 
	{
		if (firstAvailable == nullptr) {
			assert(false && "No more entities available");
			return nullptr;
		}

		Entity* newEntity = firstAvailable;
		firstAvailable = newEntity->getNext();
		bool inUse = true;
		newEntity->setEntity(inUse);
		T* ent = new (newEntity) T();
		return ent;
	}

	void destroyEntity(T* entity)
	{
		printf("Destroying entity %p\n", entity);
		assert(entity != nullptr && "Entity is null");
		entity->~T();
		entity->setNext(firstAvailable);
		firstAvailable = entity;
	}


private:
	alignas(T) char entities[PoolSize][sizeof(T)];
	Entity* firstAvailable = nullptr;
};
