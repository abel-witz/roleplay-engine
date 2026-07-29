#ifndef SCENE_H
#define SCENE_H

#include "entity_manager.h"
#include "game_data.h"

class Scene {
private:
    GameData* data;
    EntityManager entityManager;
    Scene();

public:

    void Update();
    void Draw();

    friend class Game;
};

#endif