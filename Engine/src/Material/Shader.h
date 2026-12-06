#ifndef SHADER
#pragma once

#include <string>
#include <filesystem>
#include <fstream>
#include <iostream>

class Shader
{
public:
    Shader(std::string shaderFilename) : mShaderFilename(shaderFilename) {}

    // Setters
    void setShaderFilename(const std::string& filename) { mShaderFilename = filename; }

    // Getters
    std::string getShaderFilename() const { return mShaderFilename; }
    std::string getShadercode(const std::string& filepath) const;
    bool getFileExists() const;

private:
    std::string mShaderFilename;
};

#endif // !SHADER
