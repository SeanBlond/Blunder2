#ifndef SHJADER_RESOURCE_ELEMENT
#pragma once

#include "ResourceElement.h"

class ShaderUIResource : public UIResource
{
public:
    // Constructor
    ShaderUIResource(UIQuad quad, uint16_t shaderKey)
        : mShaderKey(shaderKey), UIResource(quad, "SHADER", UI_FOLDER) {  updateName(); }

    // Override Functions (UIResource)
    void deleteResource() override
    {
        std::cout << "DELTE SHADER " << mShaderKey << std::endl;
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
    }
    void drawElementSymbol(GraphicsRenderer* renderer, const UIQuad& symbolQuad, const float& layerOffset) override
    {
        // TODO: Create shadercode icon

        // TEMP: Drawing a rect with an 'S' in the center
        renderer->addRectangle(symbolQuad.getSDL_FRect(), layerOffset, smath::Color(1.0));
        renderer->addText("S", symbolQuad.Center(), layerOffset + 0.01f, renderer->getTextSize(TEXT_LARGE), smath::Color(0.75f), TEXT_H_CENTER, TEXT_V_MIDDLE);
    }

private:
    uint16_t mShaderKey = 0;
};

#endif // !SHJADER_RESOURCE_ELEMENT
