add_library(
    OBJECTS STATIC

    # Include Header
    "include/Objects/Objects.h"

    # GameObject
    "src/GameObject/GameObject.h"
    "src/GameObject/GameObject.cpp"

    # GameObject - Behavior
    "src/GameObject/Behavior/Behavior.h" 

    # Time
    "src/Time/Time.h"
    "src/Time/Time.cpp"

)
target_include_directories(OBJECTS PUBLIC include)

target_link_libraries(OBJECTS PUBLIC SDL3::SDL3)