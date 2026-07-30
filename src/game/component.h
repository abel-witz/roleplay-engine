#ifndef COMPONENT_H
#define COMPONENT_H

#include <string>
#include "glm/glm.hpp"
#include <box3d/box3d.h>

class Component {
public:
    virtual ~Component() = default;
    virtual const char* GetType() const = 0;

    friend class Game;
};

class C_Transform : public Component {
public:
    glm::vec3 position;
    glm::vec3 rotation;
    glm::vec3 scale;

    C_Transform(glm::vec3 pos = glm::vec3(0.0f), glm::vec3 rot = glm::vec3(0.0f), glm::vec3 scl = glm::vec3(1.0f));
    ~C_Transform() override = default;
    const char* GetType() const override;
    friend class Game;
};

class C_Mesh : public Component {
private:
    std::string oldMeshPath = "";

public:
    std::string meshPath = "";
    
    C_Mesh(const std::string& path);
    ~C_Mesh() override = default;
    const char* GetType() const override;
    friend class Game;
};

class C_Texture : public Component {
private:
    std::string oldTexturePath = "";

public:
    std::string texturePath = "";
    
    C_Texture(const std::string& path);
    ~C_Texture() override = default;
    const char* GetType() const override;
    friend class Game;
};

class C_Camera : public Component {
public:
    glm::vec3 position;
    glm::vec3 direction;
    float fov;

    C_Camera(glm::vec3 pos = glm::vec3(0.0f), glm::vec3 dir = glm::vec3(0.0f, 0.0f, -1.0f), float fov = 45.0f);
    ~C_Camera() override = default;
    const char* GetType() const override;
    friend class Game;
};

class C_RigidBody : public Component {
private:
    bool instancied = false;
    std::string oldPhysicsMeshPath;

public:
    b3BodyId bodyId;
    std::string physicsMeshPath;
    b3MotionLocks motionsLocks;

    C_RigidBody(const std::string& path = "mesh");
    ~C_RigidBody() override = default;
    const char* GetType() const override;
    friend class Game;
};

#endif