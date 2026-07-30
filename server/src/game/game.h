#ifndef GAME_H
#define GAME_H

#include "scene.h"
#include "../input/input.h"
#include "game_data.h"
#include <box3d/box3d.h>

class Game {
private:
    Scene* currentScene;
    b3WorldId worldId;

public:
    Game();
    ~Game();
    GameData data;
    
    void Update();
};

#endif