#include <glad/glad.h>
#include "game.h"
#include "component.h"
#include "../graphics/mesh_manager.h"
#include "glm/gtc/matrix_transform.hpp"
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

Game::Game() {
    currentScene = new Scene();
}

Game::~Game() {
    delete currentScene;
}

void Game::Draw() {
    if (currentScene) {
        C_Camera* cam = nullptr;
        for (auto& entity : currentScene->entityManager.GetEntities("Player")) {
            cam = static_cast<C_Camera*>(entity->GetComponent("Camera"));
            if (cam) break;
        }

        if (!cam) {
            std::cerr << "No camera found in the scene!" << std::endl;
            return;
        }

        for (auto& entity : currentScene->entityManager.GetEntities()) {
            C_Transform* transform = static_cast<C_Transform*>(entity->GetComponent("Transform"));
            C_Mesh* mesh = static_cast<C_Mesh*>(entity->GetComponent("Mesh"));

            if (transform && mesh) {
                if (mesh->meshPath != mesh->oldMeshPath) {
                    MeshManager::LoadMeshInstance(mesh->meshPath.c_str());
                    mesh->oldMeshPath = mesh->meshPath;
                }

                MeshManager::MeshData* meshData = MeshManager::GetMeshData(mesh->meshPath.c_str());

                if (meshData) {
                    glm::mat4 model = glm::mat4(1.0f);
                    model = glm::translate(model, transform->position);
                    model = glm::rotate(model, glm::radians(transform->rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
                    model = glm::rotate(model, glm::radians(transform->rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
                    model = glm::rotate(model, glm::radians(transform->rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
                    model = glm::scale(model, transform->scale);

                    glm::mat4 view = glm::lookAt(cam->position, cam->position + cam->direction, glm::vec3(0.0f, 1.0f, 0.0f));

                    glm::mat4 projection;
                    projection = glm::perspective(cam->fov, 800.0f / 600.0f, 0.1f, 100.0f);

                    unsigned int modelLoc = glGetUniformLocation(shader->ID, "model");
                    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

                    unsigned int viewLoc = glGetUniformLocation(shader->ID, "view");
                    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
                    
                    unsigned int projectionLoc = glGetUniformLocation(shader->ID, "projection");
                    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

                    glBindVertexArray(meshData->vao);
                    glDrawArrays(GL_TRIANGLES, 0, meshData->numVertices);
                }
            }
        }

        currentScene->Draw();
    }
}