#ifndef COMPONENT_H
#define COMPONENT_H

#include <string>
#include "vec.h"

struct Component {
    virtual ~Component() = default;
    virtual const char* GetType() const = 0;
};

struct C_Transform : Component {
    Vec3 position;
    Vec3 scale; 

    ~C_Transform() override = default;
    const char* GetType() const override;
};

#endif