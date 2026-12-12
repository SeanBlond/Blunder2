add_library(
    OBJECTS STATIC

    # Include Header
    "include/Objects/Objects.h"

    # GameObject
    "src/GameObject/GameObject.h"
    "src/GameObject/GameObject.cpp"

    # GameObject - Behavior
    "src/GameObject/Behavior/Behavior.h" 
    "src/GameObject/Behavior/Behavior.cpp"
    "src/GameObject/Behavior/BaseBehavior.h"

    # Time
    "src/Time/Time.h"

    # Input
    "src/Input/GameInput.h" "src/Input/GameInput.cpp"

    # Scene Management
    "src/Scene/SceneManager.h" "src/Scene/SceneManager.cpp"

    # Materials
    "src/Material/Material.h" "src/Material/Material.cpp"
    "src/Material/Uniforms.h" "src/Material/Uniforms.cpp"
    "src/Material/MaterialMap.h" "src/Material/MaterialMap.cpp"
    "src/Material/ObjectMaterial.h"
)
target_include_directories(OBJECTS PUBLIC include)

target_link_libraries(OBJECTS PUBLIC SDL3::SDL3)
