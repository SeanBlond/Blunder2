#include <Game/Game.h>

Behavior* Game::getBehaviorFromType(const BehaviorType& type)
{
    // Creating a base behavior pointer
    Behavior* newBehavior = nullptr;

    // Assigning the new behavior dependent on the string
    switch (type)
    {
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
    }

    // Returning the new behavior
    return newBehavior;
}
Behavior* Game::getBehaviorFromString(const std::string& string)
{
    BehaviorType type = mBehaviorMap.at(string);

    // Calling the string function with the map value of the type
    return getBehaviorFromType(type);
}