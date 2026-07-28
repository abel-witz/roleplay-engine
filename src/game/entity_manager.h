#ifndef ENTITY_MANAGER
#define ENTITY_MANAGER

#include <vector>
#include <map>
#include "entity.h"

class EntityManager {
private:
    uint32_t nextId = 0;
    std::map<std::string, std::vector<Entity*>> entityMap;
    std::vector<Entity*> entities;

public:
    ~EntityManager();
    Entity* CreateEntity(const std::string& tag);
    std::vector<Entity*> GetEntities();
    std::vector<Entity*> GetEntities(const std::string& tag);
};

#endif