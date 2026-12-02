#pragma once
#include <Objects/Objects.h>
#include <smath/smath.h>

class TestBehavior : public Behavior
{
public:
    TestBehavior() : Behavior() {}

    void Update() override
    {
        // Walking
        if (mInput.getKeyHeld(KEY_A))
        {
            mObjectData.mTransform.mPosition.x -= WALK_SPEED * mTime.deltaTime();
        }
        else if (mInput.getKeyHeld(KEY_D))
        {
            mObjectData.mTransform.mPosition.x += WALK_SPEED * mTime.deltaTime();
        }

        // Rock Throwing
        if (mInput.getKeyDown(KEY_SPACE))
        {
            // Instantiating a new object at a point
            InstantiateObject("ROCK", mObjectData.mTransform.mPosition - smath::vec2(0, 1), smath::vec2(0.5f));
        }


        if(mInput.getMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            std::cout << "Mouse down at: " << mInput.getMousePosition() << std::endl;
        }
    }

private:
    const float WALK_SPEED = 5.0f;

};