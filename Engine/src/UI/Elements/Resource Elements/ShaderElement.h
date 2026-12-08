#ifndef SHJADER_RESOURCE_ELEMENT
#pragma once

#include "ResourceElement.h"

class ShaderUIResource : public UIResource
{
public:
    // Constructor
    ShaderUIResource(UIQuad quad, uint16_t shaderKey)
        : mShaderKey(shaderKey), UIResource(quad, "SHADER", UI_SHADER_FILE) {  updateName(); }

    // Override Functions (UIResource)
    void deleteResource() override
    {
        ResourceManager::getInstance()->removeShader(mShaderKey);
    }
    void updateName() override
    {
        // Try to get the material name with the key
        Shader* shader = ResourceManager::getInstance()->getShader(mShaderKey);

        // If the shader is null, set invalid resourfec name and return out
        if (!shader)
        {
            mName = "INVALID SHADER";
            return;
        }

        // Otherwise, update name to match the shaders
        mName = shader->getShaderFilename();

    }
    void clickAction() override
    {
        // Broadcasting an int event that contains the folder type
        EventSystem::getInstance()->fire(IntValueEvent(EVENT_SOFTWARE_SHADER_OPEN, (int)mShaderKey));

        // Opening the shader in the OS's file explorer (if the shader exists)
        Shader* shader = ResourceManager::getInstance()->getShader(mShaderKey);
        if (shader)
        {
            // Defining the two paths that need to be connected
            const char* basePath = SDL_GetBasePath();
            std::string relativePath = ResourceManager::getInstance()->getShaderManager()->getShadercodeFilepath(shader->getShaderFilename());

            // Attempting to connect the paths
            std::filesystem::path fullPath = std::filesystem::weakly_canonical(
                std::filesystem::path(basePath ? basePath : "") / relativePath
            );

            // Getting the path as a string
            std::string pathStr = fullPath.parent_path().generic_string();

            // Attempting to open the path
            SDL_OpenURL(pathStr.c_str());
        }
    }
    void drawElementSymbol(GraphicsRenderer* renderer, const UIQuad& symbolQuad, const float& layerOffset) override
    {
        // Drawing a file icon with an 'S' on it
        renderer->addTexQuad(symbolQuad.getSDL_FRect(), layerOffset, "File_Symbol");
        renderer->addText("S", symbolQuad.Center(), layerOffset + 0.01f, renderer->getTextSize(TEXT_LARGE), smath::Color(0.75f), TEXT_H_CENTER, TEXT_V_MIDDLE);
    }

private:
    uint16_t mShaderKey = 0;
};

#endif // !SHJADER_RESOURCE_ELEMENT
