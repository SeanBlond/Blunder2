#ifndef SCENE_LOADER
#pragma once

#include <nlohmann/json.hpp>
#include <unordered_map>
#include <Game/Game.h>

namespace SceneLoader
{
    // Functions for loading/saving scenes
    void loadScene(SceneManager* scene, const std::string& jsonFilepath);
    void saveScene(SceneManager* scene, const std::string& jsonFilepath);
}

#endif // !SCENE_LOADER
