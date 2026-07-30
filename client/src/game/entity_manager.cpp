#include "entity_manager.h"

Entity* EntityManager::CreateEntity(const std::string& tag) {
    Entity* entity = new Entity(nextId++, tag);
    entities.push_back(entity);

    if (entityMap.count(tag) == 0) {
        entityMap[tag] = std::vector<Entity*>();
    }

    entityMap[tag].push_back(entity);

    return entity;
}

std::vector<Entity*> EntityManager::GetEntities() {
    return entities;
}

std::vector<Entity*> EntityManager::GetEntities(const std::string& tag) {
    if (entityMap.count(tag) == 0) {
        return std::vector<Entity*>();
    }

    return entityMap[tag];
}

EntityManager::~EntityManager() {
    for (auto& ent : entities) {
        delete ent;
    }
}