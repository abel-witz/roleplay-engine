#include "scene.h"

Scene::Scene() {
    Entity* cube = entityManager.CreateEntity("Static");
    cube->AttachComponent("Transform", new C_Transform(glm::vec3(0.0f, 0.0f, -3.0f)));
    cube->AttachComponent("Mesh", new C_Mesh("./assets/models/cube.obj"));

    Entity* localPlayer = entityManager.CreateEntity("Player");
    localPlayer->AttachComponent("Transform", new C_Transform(glm::vec3(0.0f, 0.0f, 0.0f)));
    localPlayer->AttachComponent("Camera", new C_Camera(glm::vec3(0.0f, 0.3f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f), 90.0f));
}

void Scene::Update() {

}

void Scene::Draw() {
    
}