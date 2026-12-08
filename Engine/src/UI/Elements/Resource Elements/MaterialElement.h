#ifndef MATERIAL_RESOURCE_ELEMENT
#pragma once

#include "ResourceElement.h"

class MaterialUIResource : public UIResource
{
public:
    // Constructor
    MaterialUIResource(UIQuad quad, uint16_t materialKey)
        : mMaterialKey(materialKey), UIResource(quad, "MATERIAL", UI_MATERIAL_FILE) { updateName(); }

    // Override Functions (UIResource)
    void deleteResource() override
    {
        ResourceManager::getInstance()->removeMaterial(mMaterialKey);
    }
    void updateName() override
    {
        // Try to get the material name with the key
        MaterialWrapper* material = ResourceManager::getInstance()->getMaterial(mMaterialKey);

        // If the material is null, set invalid resourfec name and return out
        if (!material)
        {
            mName = "INVALID MATERIAL";
            return;
        }

        // Otherwise, update name to match the materials
        mName = material->getMaterial()->getName();
    }
    void clickAction() override
    {
        // Broadcasting an int event that contains the folder type
        EventSystem::getInstance()->fire(IntValueEvent(EVENT_SOFTWARE_MATERIAL_OPEN, (int)mMaterialKey));
    }
    void drawElementSymbol(GraphicsRenderer* renderer, const UIQuad& symbolQuad, const float& layerOffset) override
    {
        // Drawing a file icon with an 'M' on it
        renderer->addTexQuad(symbolQuad.getSDL_FRect(), layerOffset, "File_Symbol");
        renderer->addText("M", symbolQuad.Center(), layerOffset + 0.01f, renderer->getTextSize(TEXT_LARGE), smath::Color(0.75f), TEXT_H_CENTER, TEXT_V_MIDDLE);
    }

private:
    uint16_t mMaterialKey = 0;
};

#endif // !MATERIAL_RESOURCE_ELEMENT
