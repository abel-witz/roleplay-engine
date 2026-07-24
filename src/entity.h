#ifndef ENTITY_H
#define ENTITY_H

#include <map>
#include <string>
#include <cstdint>
#include "component.h"

class Entity {
private:
    uint32_t id;
    std::string tag;
    std::map<std::string, Component*> components;

    Entity(uint32_t id, std::string tag);
    ~Entity();

public:
    uint32_t GetId() const;
    std::string GetTag() const;
    Component* GetComponent(std::string type);
    void AttachComponent(std::string type, Component* comp);

    friend class EntityManager;
};

#endif