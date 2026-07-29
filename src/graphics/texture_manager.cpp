#include "texture_manager.h"
#include <glad/glad.h>
#include "../stb_image.h"
#include <iostream>

std::map<std::string, unsigned int> TextureManager::textureCounters;
std::map<std::string, unsigned int> TextureManager::textures;

void TextureManager::LoadTextureInstance(const char* path) {
    // Implementation for loading texture instance
    if (textures.find(path) != textures.end()) {
        textureCounters[path]++;
        return;
    }

    int width, height, nrChannels;
    unsigned char *imageData = stbi_load(path, &width, &height, &nrChannels, 0);

    if (!imageData) {
        std::cout << "Failed to load texture: " <<  stbi_failure_reason() << std::endl;
        return;
    } else if (nrChannels < 3 || nrChannels > 4) {
        std::cout << "Failed to load texture: incorrect number of color channels" << std::endl;
        return;
    }

    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    if (nrChannels == 4)
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, imageData);
    else if (nrChannels == 3)
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, imageData);
    
    glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(imageData);

    textures[path] = texture;
    textureCounters[path] = 1;
}

unsigned int TextureManager::GetTextureId(const char* path) {
    if (textures.find(path) != textures.end()) {
        return textures[path];
    }
    return 0;
}

void TextureManager::UnloadTextureInstance(const char* path) {
    textureCounters[path]--;
    if (textureCounters[path] <= 0) {
        glDeleteTextures(1, &textures[path]);
        textures.erase(path);
        textureCounters.erase(path);
    }
}