#include "../../src/Behaviors/Player.h"
#include "../../src/Behaviors/Rock.h"
#include "../../src/Behaviors/Bird.h"
#include "../../src/Behaviors/BirdDropping.h"
#include "../../src/Behaviors/BirdSpawner.h"

struct Game
{
    // Enum for behavior types
    enum BehaviorType 
    { 
        BIRD,
        BIRD_DROPPING,
        BIRD_SPAWNER,
        PLAYER,
        ROCK,
        ROCK_MANAGER,
    };

    // Behavior getters
    static Behavior* getBehaviorFromString(const std::string& string);
    static Behavior* getBehaviorFromType(const BehaviorType& type);

    inline static const std::unordered_map<std::string, BehaviorType> mBehaviorMap =
    {
        { "Bird", BIRD },
        { "BirdDropping", BIRD_DROPPING },
        { "BirdSpawner", BIRD_SPAWNER },
        { "Player", PLAYER },
        { "Rock", ROCK },
        { "RockManager", ROCK_MANAGER },
    };
};