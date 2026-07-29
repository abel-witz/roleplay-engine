#ifndef TEXTURE_MANAGER_H
#define TEXTURE_MANAGER_H

#include <map>
#include <string>

class TextureManager {
private:
    static std::map<std::string, unsigned int> textureCounters;
    static std::map<std::string, unsigned int> textures;

public:
    static void LoadTextureInstance(const char* path);
    static unsigned int GetTextureId(const char* path);
    static void UnloadTextureInstance(const char* path);
};

#endif