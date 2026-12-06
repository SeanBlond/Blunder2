#ifndef MATERIAL
#pragma once

#include <vector>
#include <string>
#include <unordered_set>
#include <filesystem>
#include <fstream>
#include <sstream>
#include "Uniforms.h"

class Material
{
public:
    // Constructor & Deconstructor
    Material(std::string materialName, uint16_t shaderKey, std::string materialFilepath) :
        mMaterialName(materialName), mShaderKey(shaderKey), mMaterialFilepath(materialFilepath) {}
    ~Material();

    // Shadercode filepath functions
    //void loadShadercodeFile();

    // Uniforms Management functions
    void addUniform(Uniform* uniform);
    void addBlankUniform();
    void removeUniformAt(const int& index);
    void replaceUniformAt(const UniformType& newType, const int& index);
    int getUniformCount() const;
    Uniform* getUniformAtIndex(const int& index);
    void manageUniformNames();

    // Saving function
    void saveMaterialToFile();

    // Getters
    std::string getName() const { return mMaterialName; }
    std::string* getNameAddress() { return &mMaterialName; }
    std::string getMaterialFilepath() const { return mMaterialFilepath; }
    std::string getMaterialFilename() { std::filesystem::path materialPath(mMaterialFilepath); return materialPath.filename().string(); }

private:
    std::string mMaterialName = "";
    uint16_t mShaderKey = 0;
    std::string mMaterialFilepath = "";
    std::vector<Uniform*> mpUniforms;

    // Static max number of uniforms 
    static const int MAX_UNIFORM_AMOUNT = 32;

    // Friend class that will access all this data to create GPU stuff
    friend class MaterialWrapper;
};

#endif // !MATERIAL
