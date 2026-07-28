#ifndef SCENE_H
#define SCENE_H

#include "entity_manager.h"

class Scene {
private:
    EntityManager entityManager;
    Scene();

public:

    void Update();
    void Draw();

    friend class Game;
};

#endif