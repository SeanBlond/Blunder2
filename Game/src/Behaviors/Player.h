#pragma once
#include <Objects/Objects.h>
#include <smath/smath.h>
#include <vector>

#include "RockManager.h"

class PlayerBehavior : public Behavior
{
public:
    PlayerBehavior() : Behavior() {}

    void Start() override
    {
        // Setting initial health
        mHealth = MAX_HEALTH;
        mAlive = true;

        // Attempting to access the rock manager
        GameObject* rockManagerObject = FindObjectByName("Rock Manager");
        if (rockManagerObject)
        {
            mpRockManager = static_cast<RockManagerBehavior*>(rockManagerObject->getBehavior());
        }
    }

    void Update() override
    {
        // Only doing stuff if alive
        if (!mAlive)
            return;

        // Walking & Throwing direction
        if (mInput.getKeyHeld(KEY_A)) // GOING LEFT
        {
            mObjectData.mTransform.mPosition.x -= WALK_SPEED * mTime.deltaTime();
            mThrowingDirection = -0.75f * WALK_SPEED;

            mMaterial.setInt("_Walking", 1);
        }
        else if (mInput.getKeyHeld(KEY_D)) // GOING RIGHT
        {
            mObjectData.mTransform.mPosition.x += WALK_SPEED * mTime.deltaTime();
            mThrowingDirection = 0.75f * WALK_SPEED;

            mMaterial.setInt("_Walking", 1);
        }
        else
        {
            mThrowingDirection = 0.0f;
            mMaterial.setInt("_Walking", 0);
        }

        // Rock Throwing
        if (mInput.getKeyDown(KEY_SPACE) && mpRockManager)
        {
            // Attempting to spawn a rock
            mpRockManager->spawnRockAt(mObjectData.mTransform.getWorldPosition() - smath::vec2(0.0f, mObjectData.mTransform.mScale.y * 0.6), mThrowingDirection);
        }

        // Checking for rocks to pick up
        if (mpRockManager && mpRockManager->checkPlayerCollision(mObjectData.mTransform))
        {
            // Rock Regained, does nothing in this behavior
        }
    }

    void takeDamage()
    {
        // Subtracting health
        mHealth--;

        // Checking if dead
        if (mHealth <= 0)
        {
            std::cout << "PLAYER DEAD" << std::endl;
            playerDeath();
        }
    }

    void playerDeath()
    {
        mAlive = false;
    }

    Behavior* clone() const override
    {
        return new PlayerBehavior(*this);
    }

private:
    RockManagerBehavior* mpRockManager = nullptr;
    const float WALK_SPEED = 8.0f;
    float mThrowingDirection = 0.0f;
    const int MAX_HEALTH = 5;
    int mHealth = 0;
    bool mAlive = true;
};