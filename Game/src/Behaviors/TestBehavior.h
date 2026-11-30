#pragma once
#include <Objects/Objects.h>

class TestBehavior : public Behavior
{
public:
    TestBehavior() : Behavior() {}

    void Update() override
    {
        mObjectData.mTransform.mPosition.x = sin(Time::getTimeInSeconds()) * 2.0f;
    }

private:

};