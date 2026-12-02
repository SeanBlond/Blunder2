#pragma once
#include <Objects/Objects.h>
#include <smath/smath.h>

class TestBehavior : public Behavior
{
public:
    TestBehavior() : Behavior() {}

    void Update() override
    {
        // Accumulating gravity (when not on ground)
        if (mObjectData.mTransform.mPosition.y <= 0)
            mVelocity.y += GRAVITY_ACCELERATION * mTime.deltaTime();
        else
            mVelocity.y = 0;

        // Jumping
        if (mInput.getKeyDown(KEY_W))
        {
            mVelocity.y = -JUMP_FORCE;
        }

        // Walking
        if (mInput.getKeyDown(KEY_A))
        {
            mVelocity.x = -WALK_SPEED;
        }
        else if (mInput.getKeyDown(KEY_D))
        {
            mVelocity.x = WALK_SPEED;
        }

        // Rock Throwing
        if (mInput.getKeyDown(KEY_SPACE))
        {
            // Instantiating a new object at a point
            InstantiateObject("ROCK", mObjectData.mTransform.mPosition + smath::vec2(0, 1), smath::vec2(0.5f));
        }

        // Modifying position based on velocity
        mObjectData.mTransform.mPosition += mVelocity * mTime.deltaTime();


        if(mInput.getMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            std::cout << "Mouse down at: " << mInput.getMousePosition() << std::endl;
        }
    }

private:
    const float GRAVITY_ACCELERATION = 9.8f;
    const float JUMP_FORCE = 5;
    const float WALK_SPEED = 5.0f;
    smath::vec2 mVelocity;

};