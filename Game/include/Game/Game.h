#ifndef GAME
#pragma once

#include "../../src/Behaviors/Player.h"
#include "../../src/Behaviors/Rock.h"
#include "../../src/Behaviors/Bird.h"
#include "../../src/Behaviors/BirdDropping.h"
#include "../../src/Behaviors/BirdSpawner.h"
#include "../../src/Behaviors/HeartManager.h"

struct Game
{
    // Const string for game name
    inline static const std::string GAME_NAME = "A lot of Birds, not many Stones";

    // Enum for behavior types
    enum BehaviorType 
    { 
        BASE = -1,
        BIRD,
        BIRD_DROPPING,
        BIRD_SPAWNER,
        PLAYER,
        ROCK,
        ROCK_MANAGER,
        HEART_MANAGER
    };

    // Behavior getters
    static Behavior* getBehaviorFromType(const BehaviorType& type);
    static std::string getBehaviorName(const BehaviorType& type) { return mBehaviorMap.at(type); }
    static std::unordered_map<BehaviorType, std::string> getBehaviorMap() { return mBehaviorMap; }

    // Map of behavior types to behavior strings
    inline static const std::unordered_map<BehaviorType, std::string> mBehaviorMap =
    {
        { BASE,             "Base"},
        { BIRD,             "Bird"},
        { BIRD_DROPPING,    "BirdDropping"},
        { BIRD_SPAWNER,     "BirdSpawner"},
        { PLAYER,           "Player"},
        { ROCK,             "Rock"},
        { ROCK_MANAGER,     "RockManager"},
        { HEART_MANAGER,    "HeartManager"},
    };
};

#endif // !GAME