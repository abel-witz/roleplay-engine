#include "entity.h"

Entity::Entity(uint32_t id, std::string tag) : id(id), tag(tag) {}

Entity::~Entity() {
    for (auto& pair : components) {
        delete pair.second;
    }
}

uint32_t Entity::GetId() const {
    return id;
}

std::string Entity::GetTag() const {
    return tag;
}

Component* Entity::GetComponent(std::string type) {
    if (components.count(type) == 0) {
        return nullptr;
    }

    return components.at(type);
}

void Entity::AttachComponent(std::string type, Component* comp) {
    components[type] = comp;
}