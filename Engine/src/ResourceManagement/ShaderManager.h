#ifndef SHADER_MANAGER
#pragma once

#include <unordered_map>
#include <cstdlib>
#include "../Material/Shader.h"
#include <smath/smath.h>

class ShaderManager
{
public:
    // Consgtructor & Deconstructor
    ShaderManager() {}
    ~ShaderManager() { cleanup(); }

    // Data management functions
    bool init(const std::string& projectRoot);
    void cleanup();

    // Shader loading & saving
    void loadShadersFromFile();
    void saveShadersToFile();

    // Shaders map functions
    uint16_t addShader(Shader* newShader);
    void createNewShader();
    void removeShader(const uint16_t& shaderKey);
    Shader* getShader(const uint16_t& shaderKey);
    std::unordered_map<uint16_t, Shader*>* getShadersMap() { return &mpShadersMap; }

    // Filepath Getters
    std::string getShadercodeFilepath(const std::string& shadercodeFilename) const { return mProjectRootPath + SHADERS_FILEPATH + shadercodeFilename; }
    std::string getShadersListFilepath() const { return mProjectRootPath + SHADERS_FILEPATH + "shadersList.txt"; }


private:
    std::string mProjectRootPath = "";
    std::unordered_map<uint16_t, Shader*> mpShadersMap;

    // Function for generating unique keys for newly created materials
    uint16_t generateNewKey();

    const std::string SHADERS_FILEPATH = "Shaders/";
};

#endif // !SHADER_MANAGER
