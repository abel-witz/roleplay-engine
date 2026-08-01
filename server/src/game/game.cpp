#include "game.h"
#include "component.h"
#include "glm/gtc/matrix_transform.hpp"
#include <glm/gtc/type_ptr.hpp>
#include "../util/obj_loader.h"
#include "../util/util.h"
#include <iostream>

Game::Game() {
    parseConfigFile(port, slots, map);

    currentScene = new Scene();
    currentScene->data = &data;
    b3WorldDef worldDef = b3DefaultWorldDef();
    worldDef.gravity = (b3Vec3){ 0.0f, -10.0f, 0.0f };
    worldId = b3CreateWorld(&worldDef);
}

Game::~Game() {
    enet_host_destroy(server);
    delete currentScene;
}

void Game::InitializeServer() {
    ENetAddress address;

    address.host = ENET_HOST_ANY;
    address.port = port;

    server = enet_host_create(
        &address,
        slots,
        2,
        0,
        0
    );

    if (server == NULL)
    {
        fprintf (stderr, "An error occurred while trying to create an ENet server host.\n");
        exit (EXIT_FAILURE);
    }

    std::cout << "Server listening on: localhost:" << port << std::endl;
}

void Game::Update() {
    ENetEvent event;
 
    /* Wait up to 1000 milliseconds for an event. */
    while (enet_host_service (server, &event, 0) > 0)
    {
        switch (event.type)
        {
        case ENET_EVENT_TYPE_CONNECT:
            printf ("A new client connected from %x:%u.\n", 
                    event.peer -> address.host,
                    event.peer -> address.port);
    
            /* Store any relevant client information here. */
            event.peer -> data = (void*)"Client information";
    
            break;
    
        case ENET_EVENT_TYPE_RECEIVE:
            printf ("A packet of length %u containing %s was received from %s on channel %u.\n",
                    event.packet -> dataLength,
                    event.packet -> data,
                    event.peer -> data,
                    event.channelID);
    
            /* Clean up the packet now that we're done using it. */
            enet_packet_destroy (event.packet);
            
            break;
        
        case ENET_EVENT_TYPE_DISCONNECT:
            printf ("%s disconnected.\n", event.peer -> data);
    
            /* Reset the peer's client information. */
    
            event.peer -> data = NULL;
        }
    }

    if (currentScene) {
        currentScene->Update();

        for (auto& entity : currentScene->entityManager.GetEntities()) {
            C_RigidBody* rigidBody = static_cast<C_RigidBody*>(entity->GetComponent("RigidBody"));

            if (rigidBody) {
                // TODO: If path changed, delete the old rigidbody and set instancied to false

                C_Transform* transform = static_cast<C_Transform*>(entity->GetComponent("Transform"));
                if (transform) {
                    if (!rigidBody->instancied) {
                        const std::string meshPath = rigidBody->physicsMeshPath;

                        if (meshPath == "mesh") {
                            C_Mesh* mesh = static_cast<C_Mesh*>(entity->GetComponent("Mesh"));

                            if (mesh) {
                                
                                std::vector<glm::vec3> vertices;
                                std::vector<glm::vec2> texcoords;
                                std::vector<Face> faces;
                                
                                load_mesh_obj_data(mesh->meshPath.c_str(), vertices, texcoords, faces);

                                std::vector<int> indices;
                                for (auto& face : faces) {
                                    indices.push_back(face.vertex_indices[0]);
                                    indices.push_back(face.vertex_indices[1]);
                                    indices.push_back(face.vertex_indices[2]);
                                }

                                b3BodyDef bodyDef = b3DefaultBodyDef();
                                bodyDef.position = (b3Vec3){ transform->position.x, transform->position.y, transform->position.z };
                                b3BodyId bodyId = b3CreateBody(worldId, &bodyDef);

                                b3MeshDef def = {0};
                                def.vertices      = (b3Vec3*)vertices.data();
                                def.vertexCount   = vertices.size();
                                def.indices       = indices.data();       // 3 per triangle
                                def.triangleCount = faces.size();
                                def.weldVertices  = true;
                                def.identifyEdges = true;            // adjacency info for smooth inter-triangle normals
                                
                                b3MeshData* mesh = b3CreateMesh(&def, NULL, 0);
                                b3ShapeDef shapeDef = b3DefaultShapeDef();

                                b3CreateMeshShape(bodyId, &shapeDef, mesh, b3Vec3_one );

                                rigidBody->instancied = true;
                                rigidBody->bodyId = bodyId;
                            }
                        } else if (meshPath == "capsule") {
                            b3BodyDef bodyDef = b3DefaultBodyDef();
                            bodyDef.position = (b3Vec3){ transform->position.x, transform->position.y, transform->position.z };
                            bodyDef.type = b3_dynamicBody;
                            b3BodyId bodyId = b3CreateBody(worldId, &bodyDef);

                            b3Capsule capsule;
                            capsule.center1 = (b3Vec3){0.0f, -0.0f, 0.0f};
                            capsule.center2 = (b3Vec3){0.0f,  0.0f, 0.0f};
                            capsule.radius = 0.4f;

                            
                            b3ShapeDef shapeDef = b3DefaultShapeDef();
                            shapeDef.density = 1.0f;
                            shapeDef.baseMaterial.friction = 0.0f;
                            b3CreateCapsuleShape(bodyId, &shapeDef, &capsule);
                            rigidBody->bodyId = bodyId;
                            rigidBody->instancied = true;
                        }
                    }

                    // Synchronize the bodies
                    b3BodyId bodyId = rigidBody->bodyId;
                    b3Body_SetMotionLocks(bodyId, rigidBody->motionsLocks);
                }
            }
        }

        float timeStep = 1.0f / 60.0f;
        int subStepCount = 4;
        b3World_Step(worldId, timeStep, subStepCount);

        for (auto& entity : currentScene->entityManager.GetEntities()) {
            C_RigidBody* rigidBody = static_cast<C_RigidBody*>(entity->GetComponent("RigidBody"));
            if (rigidBody) {
                C_Transform* transform = static_cast<C_Transform*>(entity->GetComponent("Transform"));
                if (transform) {
                    // Synchronize the bodies
                    b3BodyId bodyId = rigidBody->bodyId;
                    b3WorldTransform bodyTransform = b3Body_GetTransform(bodyId);
                    transform->position.x = bodyTransform.p.x;
                    transform->position.y = bodyTransform.p.y;
                    transform->position.z = bodyTransform.p.z;
                }
            }
        }
    }
}