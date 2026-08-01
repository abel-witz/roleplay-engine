#ifndef UTIL_H
#define UTIL_H

#include <glm/glm.hpp>
#include <box3d/box3d.h>
#include <string>
#include <cstring>
#include <iostream>

inline b3Vec3 ToB3(glm::vec3 v)
{
    return b3Vec3{v.x, v.y, v.z};
}

inline glm::vec3 ToGLM(b3Vec3 v)
{
    return glm::vec3(v.x, v.y, v.z);
}

inline void parseConfigFile(int &port, int &slots, std::string& map) {
    FILE* file = fopen("server.cfg", "r");
    if (!file) {
        fprintf(stderr, "Could not load server.cfg");
        return;
    }

    char current_line[128];
    char* result;
    while (result = fgets(current_line, 128, file)) {
        if (strncmp(current_line, "port = ", strlen("port = ")) == 0) {
            char value[100];
            if (sscanf(current_line, "port = %s", value) != 1) {
                std::cerr << "Error while loading server.cfg" << std::endl;
                return;
            }
            port = atoi(value);
        } else if (strncmp(current_line, "slots = ", strlen("slots = ")) == 0) {
            char value[100];
            if (sscanf(current_line, "slots = %s", value) != 1) {
                std::cerr << "Error while loading server.cfg" << std::endl;
                return;
            }
            slots = atoi(value);
        } else if (strncmp(current_line, "map = ", strlen("map = ")) == 0) {
            char value[100];
            if (sscanf(current_line, "map = %s", value) != 1) {
                std::cerr << "Error while loading server.cfg" << std::endl;
                return;
            }
            map = std::string(value);
        }
    }
}

#endif