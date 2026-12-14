#pragma once
#include <Objects/Objects.h>
#include <smath/smath.h>
#include "Rock.h"

class RockManagerBehavior : public Behavior
{
public:
    RockManagerBehavior() : Behavior() {}

    void Start() override
    {
        // Resetting the list 
        for (int i = 0; i < MAX_ROCK_COUNT; i++)
        {
            mpRocks[i] = nullptr;
        }
        mRocksActive = 0;
    }

    // Functions for spawning/accessing/removing rocks
    void spawnRockAt(const smath::vec2& position, const float& throwingDirection)
    {
        // Looping through each rock space to see if it is available
        for (int i = 0; i < MAX_ROCK_COUNT; i++)
        {
            // Checking if the rock is null
            if (!mpRocks[i])
            {
                // Instantiating a new object at a point
                GameObject* rock = InstantiateParentedObject("ROCK", position, smath::vec2(0.5f));
                rock->setMaterial(mMaterialMap.getMaterial("Rock"));

                // Defining the behavior
                RockBehavior* behavior = new RockBehavior();
                behavior->setXVelocity(throwingDirection);
                rock->changeBehavior(behavior);

                // Setting the transform to reference the new rock
                mpRocks[i] = behavior;

                // Increasing number of rocks tracked
                mRocksActive++;

                // Breaking out of the loop
                break;
            }
        }
    }
    bool checkPlayerCollision(const smath::transform2D& transform)
    {
        // If there are no rocks active, return false
        if (mRocksActive <= 0)
            return false;

        // Looping through each non-null rock
        for (int i = 0; i < MAX_ROCK_COUNT; i++)
        {
            // Skipping if the rock is null
            if (!mpRocks[i])
                continue;

            // Checking for collision 
            if (smath::transform2D::checkForTransform2DCollision(transform, mpRocks[i]->mObjectData.mTransform))
            {
                // Destroying the rock
                mpRocks[i]->Destroy();

                // Setting the rock to be null
                mpRocks[i] = nullptr;

                // Decreasing number of rocks tracked
                mRocksActive--;

                // Returning true
                return true;
            }
        }

        // Otherwise, return false
        return false;
    }
    bool checkBirdCollision(const smath::transform2D& transform)
    {
        // If there are no rocks active, return false
        if (mRocksActive <= 0)
            return false;

        // Looping through each non-null rock
        for (int i = 0; i < MAX_ROCK_COUNT; i++)
        {
            // Skipping if the rock is null
            if (!mpRocks[i])
                continue;

            // Checking if the rock has already hit two birds
            if (mpRocks[i]->mBirdsHit >= 2)
                continue;

            // Checking for collision 
            if (smath::transform2D::checkForTransform2DCollision(transform, mpRocks[i]->mObjectData.mTransform))
            {
                // Increasing bird hit count
                mpRocks[i]->mBirdsHit++;

                // Returning true
                return true;
            }
        }

        // Otherwise, return false
        return false;
    }

    Behavior* clone() const override
    {
        return new RockManagerBehavior(*this);
    }

private:
    static constexpr int MAX_ROCK_COUNT = 10;
    RockBehavior* mpRocks[MAX_ROCK_COUNT];
    int mRocksActive = 0;
};