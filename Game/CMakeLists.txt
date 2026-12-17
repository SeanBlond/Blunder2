add_library(
    GAME STATIC

    # Include Header
    "include/Game/Game.h"
    "src/Game.cpp"

    # Behaviors
    "src/Behaviors/Player.h" 
    "src/Behaviors/BirdDropping.h" 
    "src/Behaviors/RockManager.h"
    "src/Behaviors/Bird.h"
    "src/Behaviors/Rock.h"
    "src/Behaviors/BirdSpawner.h" "src/Behaviors/BirdSpawner.cpp"
    "src/Behaviors/HeartManager.h"
 "src/Behaviors/Behaviors.h")
target_include_directories(GAME PUBLIC include)