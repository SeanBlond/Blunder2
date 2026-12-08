#include "MaterialMap.h"

// Updating the static map
std::unordered_map<std::string, Material*> MaterialMap::mpMaterialsMap;

// Defining the getter
Material* MaterialMap::getMaterial(const std::string& key)
{
    // Finding the material (if it exists)
    auto material = mpMaterialsMap.find(key);

    // If the material doesn't exist, return null
    if (material == mpMaterialsMap.end())
        return nullptr;

    // Returnning the succesfully found material
    return material->second;
}