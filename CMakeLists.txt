cmake_minimum_required (VERSION 3.28.3)
project ("Blunder2")
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_COMPILE_WARNING_AS_ERROR ON)
include(FetchContent)

# Finding the various SDL libraries from vcpkg
find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)
find_package(SDL3_ttf CONFIG REQUIRED)
find_package(SDL3_shadercross CONFIG REQUIRED)

# Fetching nlohmann's' json library
FetchContent_Declare(
    nlohmannJSON    
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(nlohmannJSON)

# Creating the executable
add_executable(
    BlunderEngine
    
    # Icon
    "Apps/resources/bl2Resources.rc"

    # Engine Main
    "Apps/src/EngineMain.cpp"
 "Objects/include/Objects/Objects.h")

# Custom libraries for smath and engine
add_subdirectory(SMATH)
add_subdirectory(OBJECTS)
add_subdirectory(GAME)
add_subdirectory(ENGINE)

# Adding smath & objects to the engine
target_link_libraries(OBJECTS PUBLIC SMATH)
target_link_libraries(GAME PUBLIC OBJECTS)
target_link_libraries(ENGINE PUBLIC GAME)

# Linking the Engine to the Project
target_link_libraries(BlunderEngine PRIVATE ENGINE)

# Adding resources folder to the executable
add_custom_command(TARGET BlunderEngine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
    ${CMAKE_CURRENT_SOURCE_DIR}/Engine/resources
    $<TARGET_FILE_DIR:BlunderEngine>/resources
)