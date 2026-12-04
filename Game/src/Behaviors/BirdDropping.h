#pragma once
#include <Objects/Objects.h>
#include <smath/smath.h>

class BirdDroppingBehavior : public Behavior
{
public:
    BirdDroppingBehavior() : Behavior() {}

    void Start() override
    {
        // Setting the drop timer
        mDropTimer = 0.0f;

        // Setting initial velocity value
        mVelocity = 2.0f;

    }
    void Update() override
    {
        // Decreasing timer
        mDropTimer += mTime.deltaTime();

        // Applying gravital acceleration
        mVelocity += GRAVITY * mTime.deltaTime();
        mObjectData.mTransform.mPosition.y += mVelocity * mTime.deltaTime();

        // Checking if the dropping should be destroyed
        if (mDropTimer >= MAX_FALL_TIME || mObjectData.mTransform.mPosition.y >= GROUND_LEVEL)
        {
            // Destroying the object
            Destroy();
        }
    }


    Behavior* clone() const override
    {
        return new BirdDroppingBehavior(*this);
    }

private:
    const float GRAVITY = 20.0f;
    const float GROUND_LEVEL = 5.0f;
    const float MAX_FALL_TIME = 5.0f;
    float mDropTimer = 0.0f;
    float mVelocity = 0.0f;
};