add_library(
    GAME STATIC

    # Include Header
    "include/Game/Game.h"
    "src/Game.cpp"

    # Behaviors
    "src/Behaviors/TestBehavior.h"

)
target_include_directories(GAME PUBLIC include)