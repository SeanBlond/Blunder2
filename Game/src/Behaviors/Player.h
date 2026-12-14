#pragma once
#include <Objects/Objects.h>
#include <smath/smath.h>
#include <vector>

#include "RockManager.h"
#include "HeartManager.h"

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
        // Attempting to access the heart manager
        GameObject* heartManagerObject = FindObjectByName("Heart Manager");
        if (heartManagerObject)
        {
            mpHeartManager = static_cast<HeartManagerBehavior*>(heartManagerObject->getBehavior());
            mpHeartManager->spawnHearts(mHealth);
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

        // Clamping player position
        mObjectData.mTransform.mPosition.x = smath::clamp(mObjectData.mTransform.mPosition.x, X_BOUNDS);

        // Rock Throwing
        if (mInput.getKeyDown(KEY_SPACE) && mpRockManager)
        {
            // Attempting to spawn a rock
            mpRockManager->spawnRockAt(mObjectData.mTransform.getWorldPosition() - smath::vec2(0.0f, mObjectData.mTransform.mScale.y * 0.6), mThrowingDirection);
        }

        if (mInput.getKeyDown(KEY_K))
        {
            takeDamage();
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

        // Updating the heart manager (if it exists)
        if (mpHeartManager)
            mpHeartManager->setHearts(mHealth);

        // Checking if dead
        if (mHealth <= 0)
        {
            mMaterial.setInt("_Walking", 0);
            playerDeath();
        }
    }

    void playerDeath()
    {
        // Setting alive to false
        mAlive = false;

        // Changing the player's transform to lie down
        mObjectData.mTransform.mRotation = -90.0f;
        mObjectData.mTransform.mPosition += smath::vec2(2.0f, 1.5f);
    }

    Behavior* clone() const override
    {
        return new PlayerBehavior(*this);
    }

private:
    RockManagerBehavior* mpRockManager = nullptr;
    HeartManagerBehavior* mpHeartManager = nullptr;
    const float WALK_SPEED = 8.0f;
    const smath::vec2 X_BOUNDS = smath::vec2(-15, 15);
    float mThrowingDirection = 0.0f;
    const int MAX_HEALTH = 5;
    int mHealth = 0;
    bool mAlive = true;
};