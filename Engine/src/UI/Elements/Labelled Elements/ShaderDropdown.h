#ifndef SHADER_DROPDOWN
#pragma once

#include "../../UIElement.h"
#include <Objects/Objects.h>

class ShaderDropdown : public UIElement
{
public:
    ShaderDropdown(UIQuad quad, Material* material, Event* clickEvent = nullptr)
        : mpMaterial(material), mpClickEvent(clickEvent), UIElement(quad, UI_DROPDOWN)
    {
        generateInteractable();
        storeShaderName();
    }
    ~ShaderDropdown() { delete mpClickEvent; mpClickEvent = nullptr; }

    // Override functions
    void generateInteractable() override;
    void onClick(MouseClickData clickData) override;
    void onHold(MouseClickData clickData) override;
    void onRelease(MouseClickData clickData) override;
    void drawElement(GraphicsRenderer* renderer, float layerOffset) override;

    // Function for defining and storing the game object's material's name
    void storeShaderName();

private:
    // Private stuct for containing dropdown option info
    struct DropdownInfo
    {
        uint16_t mKey;
        std::string mName;
    };

    Material* mpMaterial = nullptr; // DOES NOT OWN, DO NOT DEALLOCATE
    std::string mStoredShaderName = "";
    Event* mpClickEvent;

    // Interaction Elements
    UIQuad mInteractableQuad;
    std::vector<DropdownInfo> mShaderOptions;
    int mIndex = 0;
    bool mDroppedDown = false;
};

#endif // !SHADER_DROPDOWN
