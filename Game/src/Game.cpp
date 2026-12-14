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
        break;

    case BIRD:
        newBehavior = new BirdBehavior();
        break;

    case BIRD_DROPPING:
        newBehavior = new BirdDroppingBehavior();
        break;

    case BIRD_SPAWNER:
        newBehavior = new BirdSpawnerBehavior();
        break;

    case PLAYER:
        newBehavior = new PlayerBehavior();
        break;

    case ROCK:
        newBehavior = new RockBehavior();
        break;

    case ROCK_MANAGER:
        newBehavior = new RockManagerBehavior();
        break;

    case HEART_MANAGER:
        newBehavior = new HeartManagerBehavior();
        break;
    }

    // Assigning the behavior type
    if (newBehavior)
        newBehavior->mBehaviorType = (int)type;

    // Returning the new behavior
    return newBehavior;
}