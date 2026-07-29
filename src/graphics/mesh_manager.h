#ifndef MESH_MANAGER_H
#define MESH_MANAGER_H

#include <map>
#include <string>

class MeshManager {
public:
    class MeshData {
    public:
        unsigned int vao;
        unsigned int numVertices;
    
        friend class MeshManager;
    private:
        unsigned int vbo;
    };

private:
    static std::map<std::string, unsigned int> meshCounters;
    static std::map<std::string, MeshData> meshes;

public:
    static void LoadMeshInstance(const char* path);
    static MeshData* GetMeshData(const char* path);
    static void UnloadMeshInstance(const char* path);
};

#endif