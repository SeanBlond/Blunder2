#pragma once
#include <Objects/Objects.h>
#include <smath/smath.h>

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
        // Decrasing wave timer if it's greater than 0
        if (mWaveTimer > 0.0f)
        {
            mWaveTimer -= mTime.deltaTime();

            // When timer reaches zero, start next wave
            if (mWaveTimer <= 0.0f)
            {
                nextWave();
            }
        }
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
    void spawnBird();
    void birdDestroyed()
    {
        // Decreasing bird counter
        mBirdsInPlay--;

        // If all birds gone, start timer to spawn wave
        if (mBirdsInPlay <= 0)
            mWaveTimer = WAVE_WAIT_TIME;
    }


    Behavior* clone() const override
    {
        return new BirdSpawnerBehavior(*this);
    }

private:
    const float WAVE_WAIT_TIME = 3.0f;
    float mWaveTimer = 0.0f;
    int mWaveNumber = 0;
    int mBirdsInPlay = 0;
};