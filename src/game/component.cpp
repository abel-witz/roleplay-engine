#include "component.h"

C_Transform::C_Transform(glm::vec3 pos, glm::vec3 rot, glm::vec3 scl) : position(pos), rotation(rot), scale(scl) {}

const char* C_Transform::GetType() const {
    return "Transform";
}

C_Mesh::C_Mesh(const std::string& path) : meshPath(path) {}

const char* C_Mesh::GetType() const {
    return "Mesh";
}

C_Camera::C_Camera(glm::vec3 pos, glm::vec3 dir, float fov) : position(pos), direction(dir), fov(fov) {}

const char* C_Camera::GetType() const {
    return "Camera";
}

C_Texture::C_Texture(const std::string& path) : texturePath(path) {}

const char* C_Texture::GetType() const {
    return "Texture";
}

C_RigidBody::C_RigidBody(const std::string& path) : physicsMeshPath(path) {};

const char* C_RigidBody::GetType() const {
    return "RigidBody";
}