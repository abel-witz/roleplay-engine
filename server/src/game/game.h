#ifndef GAME_H
#define GAME_H

#include "scene.h"
#include "../input/input.h"
#include "game_data.h"
#include <box3d/box3d.h>
#include <enet/enet.h>

class Game {
private:
    Scene* currentScene;
    b3WorldId worldId;
    ENetHost* server;

    int port;
    int slots;
    std::string map;

public:
    Game();
    ~Game();
    GameData data;
    
    void InitializeServer();
    void Update();
};

#endif