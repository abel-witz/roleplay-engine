#ifndef GAME_H
#define GAME_H

#include "scene.h"
#include "../graphics/shader.h"
#include "../input/input.h"
#include "game_data.h"

class Game {
private:
    Shader* shader;
    Scene* currentScene;

public:
    Game();
    ~Game();
    GameData data;
    
    void Update();
    void Draw();
    void SetShader(Shader* shader) { this->shader = shader; }
    Input& GetInput() { return data.input; }
};

#endif