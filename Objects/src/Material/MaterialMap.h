#ifndef MATERIAL_MAP
#pragma once

#include <unordered_map>
#include <string>
#include "Material.h"

class MaterialMap
{
public:

    // Getters
    Material* getMaterial(const std::string& key);

private:
    static std::unordered_map<std::string, Material*> mpMaterialsMap; // DOES NOT OWN MATERIAL POINTERS, DO NOT DEALLOCATE

    // Making the Material Manager a friend class so it can easily manage the map
    friend class MaterialManager;
};

#endif // !MATERIAL_MAP
