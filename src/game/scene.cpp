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
    for (auto& entity : entityManager.GetEntities("Player")) {
        C_Transform* transform = static_cast<C_Transform*>(entity->GetComponent("Transform"));
        C_RigidBody* rigidBody = static_cast<C_RigidBody*>(entity->GetComponent("RigidBody"));

        if (!rigidBody || rigidBody->bodyId.index1 == 0) continue;
        if (!transform) continue;

        if (C_Camera* cam = static_cast<C_Camera*>(entity->GetComponent("Camera"))) {
            float cameraSpeed = 0.2f;

            glm::vec3 front;
            front.x = cos(cam->direction.x) * cos(cam->direction.y);
            front.y = 0;
            front.z = sin(cam->direction.x) * cos(cam->direction.y);
            front = glm::normalize(front);

            b3Vec3 linearVelocity = b3Body_GetLinearVelocity(rigidBody->bodyId);
            b3Vec3 addition;
            linearVelocity.x *= 0.95f;
            linearVelocity.z *= 0.95f;

            if (data->input.IsKeyHeld(GLFW_KEY_W)) {
                addition.x += front.x;
                addition.y += front.y;
                addition.z += front.z;
            }
            if (data->input.IsKeyHeld(GLFW_KEY_S)) {
                addition.x -= front.x;
                addition.y -= front.y;
                addition.z -= front.z;
            }
            if (data->input.IsKeyHeld(GLFW_KEY_A)) {
                glm::vec3 speed = glm::normalize(glm::cross(front, glm::vec3(0.0f, 1.0f, 0.0f)));
                addition.x -= speed.x;
                addition.y -= speed.y;
                addition.z -= speed.z;
            }
            if (data->input.IsKeyHeld(GLFW_KEY_D)) {
                glm::vec3 speed = glm::normalize(glm::cross(front, glm::vec3(0.0f, 1.0f, 0.0f)));
                addition.x += speed.x;
                addition.y += speed.y;
                addition.z += speed.z;
            }

            addition = b3Normalize(addition);
            addition *= cameraSpeed;

            b3Body_SetLinearVelocity(rigidBody->bodyId, linearVelocity + addition);

            float mouseOffsetX, mouseOffsetY;
            data->input.GetMouseOffset(mouseOffsetX, mouseOffsetY);
            float sensitivity = 0.01f;
            mouseOffsetX *= sensitivity;
            mouseOffsetY *= sensitivity;

            cam->direction.x += mouseOffsetX;
            cam->direction.y -= mouseOffsetY;
            cam->direction.y = glm::clamp(cam->direction.y, glm::radians(-89.0f), glm::radians(89.0f));

            cam->position = transform->position + glm::vec3(0, 1.0f, 0);

            //std::cout << transform->position.x << ", " << transform->position.y << transform->position.z << std::endl;
        }
    }
}

void Scene::Draw() {
    
}