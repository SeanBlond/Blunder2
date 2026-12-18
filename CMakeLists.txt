cmake_minimum_required (VERSION 3.28.3)
include(FetchContent)

# Fetching vcpkg
FetchContent_Declare(
    vcpkg
    GIT_REPOSITORY https://github.com/microsoft/vcpkg.git
    GIT_SHALLOW    TRUE
)

# Downloading vcpkg without trying to configure it as a CMake subproject
FetchContent_GetProperties(vcpkg)
if(NOT vcpkg_POPULATED)
    FetchContent_Populate(vcpkg)
endif()

# Pointing CMake to the fetched toolchain file
set(CMAKE_TOOLCHAIN_FILE "${vcpkg_SOURCE_DIR}/scripts/buildsystems/vcpkg.cmake"
    CACHE STRING "Vcpkg toolchain file" FORCE)

# Declaring the project
project ("Blunder2")
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_COMPILE_WARNING_AS_ERROR ON)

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

# Creating the engine executable
add_executable(
    BlunderEngine
    
    # Icon
    "Apps/resources/bl2Resources.rc"

    # Engine Main
    "Apps/src/EngineMain.cpp"
)
set_target_properties(BlunderEngine PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/EngineBuild"
)

# Creating the game executable
add_executable(
    BlunderGame
    
    # Icon
    "Apps/resources/bl2Resources.rc"

    # Engine Main
    "Apps/src/GameMain.cpp"
)
set_target_properties(BlunderGame PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/GameBuild"
)

# Custom libraries for smath and engine
add_subdirectory(SMATH)
add_subdirectory(OBJECTS)
add_subdirectory(GAME)
add_subdirectory(ENGINE)

# Adding smath & objects to the engine
target_link_libraries(OBJECTS PUBLIC SMATH)
target_link_libraries(GAME PUBLIC OBJECTS)
target_link_libraries(ENGINE PUBLIC GAME)

# Linking the Engine to the Engine Executable
target_link_libraries(BlunderEngine PRIVATE ENGINE)

# Linking the Engine to the Game Executable
target_link_libraries(BlunderGame PRIVATE ENGINE)

# Adding resources folder to the executable
add_custom_command(TARGET BlunderEngine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
    ${CMAKE_CURRENT_SOURCE_DIR}/Engine/resources
    $<TARGET_FILE_DIR:BlunderEngine>/resources
)

# Adding Game Resource folder to the executable
add_custom_command(TARGET BlunderGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
    ${CMAKE_CURRENT_SOURCE_DIR}/Project
    $<TARGET_FILE_DIR:BlunderGame>/resources
)

# Adding necessary shaders to the executable
add_custom_command(TARGET BlunderGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
    ${CMAKE_CURRENT_SOURCE_DIR}/Engine/resources/SoftwareShaders
    $<TARGET_FILE_DIR:BlunderGame>/resources/SoftwareShaders
)

# Adding necessary keymap to the executable
add_custom_command(TARGET BlunderGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
    ${CMAKE_CURRENT_SOURCE_DIR}/Engine/resources/keymap/
    $<TARGET_FILE_DIR:BlunderGame>/resources/keymap/
)