#include "scene.h"
#include <iostream>

Scene::Scene() {
    /*Entity* cube = entityManager.CreateEntity("Static");
    cube->AttachComponent("Transform", new C_Transform(glm::vec3(0.0f, 0.0f, -3.0f)));
    cube->AttachComponent("Mesh", new C_Mesh("./assets/models/cube.obj"));*/

    Entity* map = entityManager.CreateEntity("Static");
    map->AttachComponent(new C_Transform());
    map->AttachComponent(new C_Mesh("./assets/models/map.obj"));
    map->AttachComponent(new C_Texture("./assets/textures/map.png"));
    map->AttachComponent(new C_RigidBody());

    Entity* localPlayer = entityManager.CreateEntity("Player");
    localPlayer->AttachComponent(new C_Transform(glm::vec3(-82.0f, 15.0f, -55.0f)));
    localPlayer->AttachComponent(new C_Camera(glm::vec3(0.0f, 0.3f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), 45.0f));
    C_RigidBody* rigidBody = new C_RigidBody("capsule");
    rigidBody->motionsLocks.angularX = true;
    rigidBody->motionsLocks.angularZ = true;
    //rigidBody->motionsLocks.linearX = true;
    //rigidBody->motionsLocks.linearZ = true;
    localPlayer->AttachComponent(rigidBody);
}

void Scene::Update() {
    
}