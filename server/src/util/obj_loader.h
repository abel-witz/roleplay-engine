#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>
#include "glm/glm.hpp"
#include "face.h"

void load_mesh_obj_data(const char* path, std::vector<glm::vec3>& vertices, std::vector<glm::vec2>& texcoords, std::vector<Face>& faces);
 
#endif