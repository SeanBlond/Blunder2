#include <Game/Game.h>

Behavior* Game::getBehaviorFromType(const BehaviorType& type)
{
    // Creating a base behavior pointer
    Behavior* newBehavior = nullptr;

    // Assigning the new behavior dependent on the string
    switch (type)
    {
    case BASE:
        newBehavior = new BaseBehavior();
        newBehavior->mBehaviorType = (int)BASE;
        break;

    case BIRD:
        newBehavior = new BirdBehavior();
        newBehavior->mBehaviorType = (int)BIRD;
        break;

    case BIRD_DROPPING:
        newBehavior = new BirdDroppingBehavior();
        newBehavior->mBehaviorType = (int)BIRD_DROPPING;
        break;

    case BIRD_SPAWNER:
        newBehavior = new BirdSpawnerBehavior();
        newBehavior->mBehaviorType = (int)BIRD_SPAWNER;
        break;

    case PLAYER:
        newBehavior = new PlayerBehavior();
        newBehavior->mBehaviorType = (int)PLAYER;
        break;

    case ROCK:
        newBehavior = new RockBehavior();
        newBehavior->mBehaviorType = (int)ROCK;
        break;

    case ROCK_MANAGER:
        newBehavior = new RockManagerBehavior();
        newBehavior->mBehaviorType = (int)ROCK_MANAGER;
    break;
    }

    // Returning the new behavior
    return newBehavior;
}