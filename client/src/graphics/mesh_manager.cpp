#include "mesh_manager.h"
#include <glad/glad.h>
#include "../util/obj_loader.h"

std::map<std::string, unsigned int> MeshManager::meshCounters;
std::map<std::string, MeshManager::MeshData> MeshManager::meshes;

void MeshManager::LoadMeshInstance(const char* path) {
    // Implementation for loading mesh instance
    if (meshes.find(path) != meshes.end()) {
        meshCounters[path]++;
        return;
    }

    unsigned int meshId;
    glGenVertexArrays(1, &meshId);

    unsigned int vbo;
    glGenBuffers(1, &vbo);

    glBindVertexArray(meshId);

    std::vector<glm::vec3> vertices;
    std::vector<glm::vec2> texcoords;
    std::vector<Face> faces;
    load_mesh_obj_data(path, vertices, texcoords, faces);

    std::vector<float> vertexData;

    for (const auto& face : faces) {
        for (int i = 0; i < 3; ++i) {
            unsigned int vertexIndex = face.vertex_indices[i];
            unsigned int texcoordIndex = face.texture_indices[i];

            glm::vec3 vertex = vertices[vertexIndex];
            glm::vec2 texcoord = texcoords[texcoordIndex];

            for (int j = 0; j < 3; ++j) {
                vertexData.push_back(vertex[j]);
            }
            for (int j = 0; j < 2; ++j) {
                vertexData.push_back(texcoord[j]);
            }
        }
    }

    float *vertexDataArray = vertexData.data();

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertexData.size() * sizeof(float), vertexDataArray, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    meshes[path] = MeshData();
    meshes[path].vao = meshId;
    meshes[path].vbo = vbo;
    meshes[path].numVertices = static_cast<unsigned int>(vertexData.size() / 5);
    meshCounters[path] = 1;
}

MeshManager::MeshData* MeshManager::GetMeshData(const char* path) {
    if (meshes.find(path) != meshes.end()) {
        return &meshes[path];
    }
    return nullptr;
}

void MeshManager::UnloadMeshInstance(const char* path) {
    meshCounters[path]--;
    if (meshCounters[path] <= 0) {
        glDeleteVertexArrays(1, &meshes[path].vao);
        glDeleteBuffers(1, &meshes[path].vbo);
        meshes.erase(path);
        meshCounters.erase(path);
    }
}