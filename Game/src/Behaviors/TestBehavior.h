#pragma once
#include <Objects/Objects.h>

class TestBehavior : public Behavior
{
public:
    TestBehavior() : Behavior() {}

    void Update() override
    {
        mObjectData.mTransform.mPosition.x = sin(mTime.getTimeInSeconds()) * 2.0f;

        // Checking for key input
        if (mInput.getKeyHeld(KEY_W))
        {
            mObjectData.mTransform.mPosition.y += 5.0f * mTime.deltaTime();
        }

        if(mInput.getMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            std::cout << "Mouse down at: " << mInput.getMousePosition() << std::endl;
        }
    }

private:

};