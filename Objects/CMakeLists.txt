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
#target_link_libraries(OBJECTS PUBLIC $<IF:$<TARGET_EXISTS:SDL3_image::SDL3_image-shared>,SDL3_image::SDL3_image-shared,SDL3_image::SDL3_image-static>)
#target_link_libraries(OBJECTS PUBLIC SDL3_ttf::SDL3_ttf)
#target_link_libraries(OBJECTS PUBLIC SDL3_shadercross::SDL3_shadercross-shared)