#pragma once
#include <Objects/Objects.h>
#include <smath/smath.h>

class RockBehavior : public Behavior
{
public:
    RockBehavior() : Behavior() {}

    void Start() override
    {
        // Setting initial velocity value
        mVelocity.y = -20.0f;

    }
    void Update() override
    {
        // Updating on ground value
        mOnGround = (mObjectData.mTransform.mPosition.y >= GROUND_LEVEL);

        // Applying gravity if the rock isn't on the ground
        if (!mOnGround)
            mVelocity.y += GRAVITY * mTime.deltaTime();

        // Doing some other physics stuff if on ground
        else
        {
            // Resetting y velocity if it's above a certain threshold
            if (abs(mVelocity.y) > 0.1f)
                mVelocity.y = 0.0f;

            // Dampining x velocity due to friction
            if (abs(mVelocity.x) > 0.1f)
                mVelocity.x += (smath::isNegative(mVelocity.x) ? 1.0f : -1.0f) * GROUND_FRICTION * mTime.deltaTime();
        }
        // Setting the position of the rock
        mObjectData.mTransform.mPosition += mVelocity * mTime.deltaTime();
        
        // Bouncing the rock if it hits the sides
        if (mObjectData.mTransform.mPosition.x <= X_BOUNDS.x || mObjectData.mTransform.mPosition.x >= X_BOUNDS.y)
        {
            // Clamping the x position
            mObjectData.mTransform.mPosition.x = smath::clamp(mObjectData.mTransform.mPosition.x, X_BOUNDS.x, X_BOUNDS.y);

            // Flip the x-velocity
            mVelocity.x = -0.5 * mVelocity.x;
        }

        // Clamping the y position
        mObjectData.mTransform.mPosition.y = smath::min(mObjectData.mTransform.mPosition.y, GROUND_LEVEL);
    }

    void setXVelocity(float value) { this->mVelocity.x = value; }

    Behavior* clone() const override
    {
        return new RockBehavior(*this);
    }

    int mBirdsHit = 0;

private:
    const float GRAVITY = 20.0f;
    const float GROUND_FRICTION = 20.0f;
    const float GROUND_LEVEL = 4.8f;
    const smath::vec2 X_BOUNDS = smath::vec2(-15, 15);
    smath::vec2 mVelocity = 0.0f;
    bool mOnGround = false;
};