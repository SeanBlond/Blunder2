#ifndef BEHAVIOR
#pragma once

#include <smath/smath.h>
#include "../../Time/Time.h"
#include "../../Input/GameInput.h"

// Struct for containing the game object data that will be referenced in a behaviour
struct ObjectData
{
    ObjectData(std::string objectName, smath::transform2D transform, uint16_t materialKey = 0, bool objectActive = true)
        : mTransform(transform), mName(objectName), mMaterialKey(materialKey), mActive(objectActive) {}

    smath::transform2D mTransform;
    std::string mName = "";
    uint16_t mMaterialKey = 0;
    bool mActive = true;
};

class Behavior
{
public:
    Behavior() : mObjectData("", smath::transform2D()) {}
    Behavior(ObjectData objectData) : mObjectData(objectData) {}
    Behavior(std::string name, smath::transform2D transform) : mObjectData(name, transform) {}

    // Virtual Functions
    virtual void Start() {}
    virtual void End() {}
    virtual void Update() {}

    // Object Data
    ObjectData mObjectData;    

    // Static members
    static Time mTime;
    static GameInput mInput;
};

#endif // !BEHAVIOR
