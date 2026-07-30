#ifndef UTIL_H
#define UTIL_H

#include <glm/glm.hpp>
#include <box3d/box3d.h>

inline b3Vec3 ToB3(glm::vec3 v)
{
    return b3Vec3{v.x, v.y, v.z};
}

inline glm::vec3 ToGLM(b3Vec3 v)
{
    return glm::vec3(v.x, v.y, v.z);
}

#endif