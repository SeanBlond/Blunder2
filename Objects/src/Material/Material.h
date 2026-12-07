#ifndef MATERIAL
#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <filesystem>
#include <fstream>
#include <sstream>
#include "Uniforms.h"

class Material
{
public:
    // Constructor & Deconstructor
    Material(std::string materialName, uint16_t shaderKey, std::string materialFilepath, uint16_t materialKey) :
        mMaterialName(materialName), mShaderKey(shaderKey), mMaterialFilepath(materialFilepath), mMatKey(materialKey) {}
    ~Material();

    // Uniforms Management functions
    void addUniform(Uniform* uniform);
    void addBlankUniform();
    void removeUniform(const std::string& key);
    void replaceUniform(const UniformType& newType, const std::string& key);
    int getUniformCount() const;
    Uniform* getUniform(const std::string& key);
    void manageUniformNames();

    // Setters
    void setShaderKey(uint16_t key) { mShaderKey = key; }

    // Saving function
    void saveMaterialToFile();

    // Getters
    std::string getName() const { return mMaterialName; }
    std::string* getNameAddress() { return &mMaterialName; }
    std::string getMaterialFilepath() const { return mMaterialFilepath; }
    std::string getMaterialFilename() { std::filesystem::path materialPath(mMaterialFilepath); return materialPath.filename().string(); }
    std::vector<Uniform*> getUniformVector() const;
    uint16_t getKey() const { return mMatKey; }
    uint16_t getShaderKey() const { return mShaderKey; }

    // Material Uniform Value Setters
    void setInt(const std::string& key, const int& value);
    void setFloat(const std::string& key, const float& value);
    void setFloat2(const std::string& key, const smath::vec2& value);
    void setFloat3(const std::string& key, const smath::vec3& value);
    void setFloat4(const std::string& key, const smath::vec4& value);

    // Material Uniform Value Getters
    int getInt(const std::string& key);
    float getFloat(const std::string& key);
    smath::vec2 getFloat2(const std::string& key);
    smath::vec3 getFloat3(const std::string& key);
    smath::vec4 getFloat4(const std::string& key);

private:
    std::string mMaterialName = "";
    std::string mMaterialFilepath = "";
    std::unordered_map<std::string, Uniform*> mpUniformsMap;
    uint16_t mShaderKey = 0;
    uint16_t mMatKey = 0;

    // Static max number of uniforms 
    static const int MAX_UNIFORM_AMOUNT = 32;

    // Private function for changing a uniform to have a valid name
    void changeToValidName(Uniform* uniform);

    // Friend class that will access all this data to create GPU stuff
    friend class MaterialWrapper;
    friend class MaterialManager;
};

#endif // !MATERIAL
