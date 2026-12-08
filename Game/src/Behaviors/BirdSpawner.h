#pragma once
#include <Objects/Objects.h>
#include <smath/smath.h>

#include "Bird.h"

class BirdSpawnerBehavior : public Behavior
{
public:
    BirdSpawnerBehavior() : Behavior() {}

    void Start() override
    {
        // Starting the first wave
        nextWave();
    }

    void Update() override
    {

    }

    void nextWave()
    {
        // Increasing the wave number
        mWaveNumber++;

        // Resetting number of birds
        mBirdsInPlay = 0;

        // Determining how many birds should be spawned
        float birdsToSpawn = smath::clamp(mWaveNumber * 3, 0, 150);

        // Looping through and creating that number of birds
        for (int i = 0; i < birdsToSpawn; i++)
        {
            spawnBird();
        }
    }
    void spawnBird()
    {
        // Creating a new game object
        std::string birdName = "Bird_" + std::to_string(mBirdsInPlay);
        GameObject* newBird = InstantiateParentedObject(birdName, smath::vec2(0), smath::vec2(2, 1));
        newBird->setMaterial(mMaterialMap.getMaterial("third"));
        
        // Attaching the bird behavior to the new object
        newBird->changeBehavior(new BirdBehavior());

        // Increasing number of birds spawned
        mBirdsInPlay++;
    }


    Behavior* clone() const override
    {
        return new BirdSpawnerBehavior(*this);
    }

private:
    int mWaveNumber = 0;
    int mBirdsInPlay = 0;
};