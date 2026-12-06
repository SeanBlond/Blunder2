#ifndef OBJECT_MATERIAL
#pragma once

#include "Material.h"

// A simple wrapper for the material type that is to be used by behaviors so they can only set/get material uniforms values
class ObjectMaterial
{
public:
    ObjectMaterial(Material* refMaterial = nullptr) : mpRefMaterial(refMaterial) {}

    // Material Uniform Value Setters
    void setInt(const std::string& key, const int& value)            { if (mpRefMaterial) mpRefMaterial->setInt(key, value); }
    void setFloat(const std::string& key, const float& value)        { if (mpRefMaterial) mpRefMaterial->setFloat(key, value); }
    void setFloat2(const std::string& key, const smath::vec2& value) { if (mpRefMaterial) mpRefMaterial->setFloat2(key, value); }
    void setFloat3(const std::string& key, const smath::vec3& value) { if (mpRefMaterial) mpRefMaterial->setFloat3(key, value); }
    void setFloat4(const std::string& key, const smath::vec4& value) { if (mpRefMaterial) mpRefMaterial->setFloat4(key, value); }

    // Material Uniform Value Getters
    int getInt(const std::string& key)            { return mpRefMaterial ? mpRefMaterial->getInt(key) : 0; }
    float getFloat(const std::string& key)        { return mpRefMaterial ? mpRefMaterial->getFloat(key) : 0; }
    smath::vec2 getFloat2(const std::string& key) { return mpRefMaterial ? mpRefMaterial->getFloat2(key) : 0; }
    smath::vec3 getFloat3(const std::string& key) { return mpRefMaterial ? mpRefMaterial->getFloat3(key) : 0; }
    smath::vec4 getFloat4(const std::string& key) { return mpRefMaterial ? mpRefMaterial->getFloat4(key) : 0; }

private:
    Material* mpRefMaterial = nullptr; // DOES NOT OWN, DO NOT DEALLOCATE


    // Private Material Setter/Getters
    friend class GameObject;
    void setMaterial(Material* newMat) { mpRefMaterial = newMat; }
    uint16_t getMaterialKey() const { return (mpRefMaterial ? mpRefMaterial->getKey() : 0); }
};

#endif // !OBJECT_MATERIAL
