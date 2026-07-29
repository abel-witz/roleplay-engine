#include "scene.h"

Scene::Scene() {
    /*Entity* cube = entityManager.CreateEntity("Static");
    cube->AttachComponent("Transform", new C_Transform(glm::vec3(0.0f, 0.0f, -3.0f)));
    cube->AttachComponent("Mesh", new C_Mesh("./assets/models/cube.obj"));*/

    Entity* map = entityManager.CreateEntity("Static");
    map->AttachComponent(new C_Transform());
    map->AttachComponent(new C_Mesh("./assets/models/map.obj"));
    map->AttachComponent(new C_Texture("./assets/textures/map.png"));

    Entity* localPlayer = entityManager.CreateEntity("Player");
    localPlayer->AttachComponent(new C_Transform(glm::vec3(0.0f, 0.0f, 0.0f)));
    localPlayer->AttachComponent(new C_Camera(glm::vec3(0.0f, 0.3f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), 45.0f));
}

void Scene::Update() {
    for (auto& entity : entityManager.GetEntities("Player")) {
        if (C_Camera* cam = static_cast<C_Camera*>(entity->GetComponent("Camera"))) {
            float cameraSpeed = 0.05f;

            glm::vec3 front;
            front.x = cos(cam->direction.x) * cos(cam->direction.y);
            front.y = sin(cam->direction.y);
            front.z = sin(cam->direction.x) * cos(cam->direction.y);
            front = glm::normalize(front);

            if (data->input.IsKeyHeld(GLFW_KEY_W)) {
                cam->position += cameraSpeed * front;
            }
            if (data->input.IsKeyHeld(GLFW_KEY_S)) {
                cam->position -= cameraSpeed * front;
            }
            if (data->input.IsKeyHeld(GLFW_KEY_A)) {
                cam->position -= glm::normalize(glm::cross(front, glm::vec3(0.0f, 1.0f, 0.0f))) * cameraSpeed;
            }
            if (data->input.IsKeyHeld(GLFW_KEY_D)) {
                cam->position += glm::normalize(glm::cross(front, glm::vec3(0.0f, 1.0f, 0.0f))) * cameraSpeed;
            }

            float mouseOffsetX, mouseOffsetY;
            data->input.GetMouseOffset(mouseOffsetX, mouseOffsetY);
            float sensitivity = 0.01f;
            mouseOffsetX *= sensitivity;
            mouseOffsetY *= sensitivity;

            cam->direction.x += mouseOffsetX;
            cam->direction.y -= mouseOffsetY;
            cam->direction.y = glm::clamp(cam->direction.y, glm::radians(-89.0f), glm::radians(89.0f));
        }
    }
}

void Scene::Draw() {
    
}