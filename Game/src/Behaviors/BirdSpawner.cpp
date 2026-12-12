#include "BirdSpawner.h"
#include "Bird.h"

// Defining the bird spawn function in the .cpp to avoid circular inclusion of Bird.h and BirdSpawner.h
void BirdSpawnerBehavior::spawnBird()
{
    // Creating a new game object
    std::string birdName = "Bird_" + std::to_string(mBirdsInPlay);
    GameObject* newBird = InstantiateParentedObject(birdName, smath::vec2(0), smath::vec2(2, 1), 0.0f, 3);
    newBird->setMaterial(mMaterialMap.getMaterial("Bird"));

    // Attaching the bird behavior to the new object
    BirdBehavior* behavior = new BirdBehavior();
    behavior->setBirdSpawner(this);
    newBird->changeBehavior(behavior);

    // Increasing number of birds spawned
    mBirdsInPlay++;
}