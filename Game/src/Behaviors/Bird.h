#pragma once
#include <Objects/Objects.h>
#include <smath/smath.h>

#include "BirdSpawner.h"
#include "BirdDropping.h"

class BirdBehavior : public Behavior
{
public:
    BirdBehavior() : Behavior() {}

    void setBirdSpawner(BirdSpawnerBehavior* spawner) { mpBirdSpawner = spawner; }

    void Start() override
    {
        // Choosing a random x and y value to spawn in
        float randomX = smath::Random::getRandomFloat(X_BOUNDS);
        float randomY = smath::Random::getRandomFloat(Y_BOUNDS);

        // Setting position
        mObjectData.mTransform.mPosition = smath::vec2(randomX, randomY);

        // Determining a random value for flight amplitude
        mFlightAmplitude = smath::Random::getRandomFloat(1.0f, 3.0f);

        // Determining a random time offset 
        mRandomTimeOffset = smath::Random::getRandomFloat(0.0f, 2.0f);

        // Setting the timer value
        mDroppingTimer = 3.0f + mRandomTimeOffset;

        // Determing a random direction to start going in
        mGoingLeft = (smath::Random::getRandomInt() % 2 == 0);

        // Attempting to access the rock manager
        GameObject* rockManagerObject = FindObjectByName("Rock Manager");
        if (rockManagerObject)
        {
            mpRockManager = static_cast<RockManagerBehavior*>(rockManagerObject->getBehavior());
        }
    }

    void Update() override
    {
        // Moving the bird along the x
        mObjectData.mTransform.mPosition.x += (mGoingLeft ? -1.0f : 1.0f) * MOVE_SPEED * mTime.deltaTime();

        // Checking if the bird's direction should be switched
        if (mObjectData.mTransform.mPosition.x <= X_BOUNDS.x && mGoingLeft)
            mGoingLeft = false;
        else if (mObjectData.mTransform.mPosition.x >= X_BOUNDS.y && !mGoingLeft)
            mGoingLeft = true;

        // Moving the bird's y position in a sinusoidal way
        mObjectData.mTransform.mPosition.y = mFlightAmplitude * sin(mTime.getTimeInSeconds() * FLIGHT_SPEED + mRandomTimeOffset);

        // Updating the dropping timer
        mDroppingTimer -= mTime.deltaTime();

        // Checking if timer is done
        if (mDroppingTimer <= 0.0f)
        {
            // Spawn in dropping
            spawnDropping();

            // Reset timer
            mDroppingTimer = 3.0f;
        }

        // Checking for rock collision
        if (mpRockManager && mpRockManager->checkBirdCollision(mObjectData.mTransform))
        {
            // Decrease bird spawner count
            if (mpBirdSpawner)
                mpBirdSpawner->birdDestroyed();

            // Destroy bird
            Destroy();
        }
    }

    void spawnDropping()
    {
        // Creating a new game object
        std::string droppingName = mObjectData.mName + "_Dropping";
        GameObject* newBirdDropping = InstantiateObject(droppingName, mObjectData.mTransform.getWorldPosition() + smath::vec2(0.0f, 0.5f), smath::vec2(0.35f), 0.0f, mObjectData.mTransform.mLayer + 1);
        newBirdDropping->setMaterial(mMaterialMap.getMaterial("Dropping"));

        // Attaching the bird dropping behavior to the new object
        newBirdDropping->changeBehavior(new BirdDroppingBehavior());
    }

    Behavior* clone() const override
    {
        return new BirdBehavior(*this);
    }

private:
    RockManagerBehavior* mpRockManager = nullptr;
    BirdSpawnerBehavior* mpBirdSpawner = nullptr;
    const smath::vec2 X_BOUNDS = smath::vec2(-10, 10);
    const smath::vec2 Y_BOUNDS = smath::vec2(-1, 1);
    const float MOVE_SPEED = 5.0f;
    const float FLIGHT_SPEED = 5.0f;
    float mFlightAmplitude = 0.0f;
    float mRandomTimeOffset = 0.0f;
    float mDroppingTimer = 0.0f;
    bool mGoingLeft = false;
};