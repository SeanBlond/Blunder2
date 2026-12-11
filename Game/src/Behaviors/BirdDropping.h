#pragma once
#include <Objects/Objects.h>
#include <smath/smath.h>

#include "Player.h"

class BirdDroppingBehavior : public Behavior
{
public:
    BirdDroppingBehavior() : Behavior() {}

    void Start() override
    {
        // Setting the drop timer
        mDropTimer = 0.0f;

        // Setting initial velocity value
        mVelocity = 4.0f;

        // Trying to access the player
        GameObject* playerObject = FindObjectByName("Player");
        if (playerObject)
        {
            mpPlayer = static_cast<PlayerBehavior*>(playerObject->getBehavior());
        }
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

        // Checking for collision with the player
        if (mpPlayer && smath::transform2D::checkForTransform2DCollision(mObjectData.mTransform, mpPlayer->mObjectData.mTransform))
        {
            // Player takes damage
            mpPlayer->takeDamage();

            // Destroying the dropping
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
    PlayerBehavior* mpPlayer = nullptr;
};