#ifndef BASE_BEHAVIOR
#pragma once

#include "Behavior.h"

class BaseBehavior : public Behavior
{
public:
    BaseBehavior() {}
    BaseBehavior(ObjectData objectData) : Behavior(objectData) {}
    BaseBehavior(std::string name, smath::transform2D transform) : Behavior(name, transform) {}

    // Does essentially nothing 
    Behavior* clone() const override
    {
        return new BaseBehavior(*this);
    }

private:
};

#endif // !BASE_BEHAVIOR