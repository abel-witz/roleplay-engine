#ifndef GAME_H
#define GAME_H

#include "scene.h"
#include "../graphics/shader.h"
#include "../input/input.h"

class Game {
private:
    Shader* shader;
    Scene* currentScene;

public:
    Game();
    ~Game();
    Input input;
    
    void Draw();
    void SetShader(Shader* shader) { this->shader = shader; }
};

#endif