#ifndef MATERIAL_WINDOW
#pragma once

#include "../UIWindows.h"
#include "../../Material/MaterialWrapper.h"

class MaterialWindow : public UIWindow, public EventListener
{
public:
    // Constructor(s)
    MaterialWindow(MaterialWrapper* material, float width, float height, float xoffset, float yoffset)
        : mpMaterial(material), UIWindow(width, height, xoffset, yoffset, "Material") { addEvents(); }
    MaterialWindow(MaterialWrapper* material)
        : mpMaterial(material), UIWindow(0, 0, 0, 0, "Material") { addEvents(); }
    ~MaterialWindow() { }

    // Functions for generating UI
    void changeMaterial(MaterialWrapper* material);
    void createMaterialElements();
    void createMaterialSettings();
    void updateElementPositions();
    UIElement* createElementFromUniform(Uniform* uniform);
    void createSettingsFromUniform(Uniform* uniform, int index, float uiScale, float& yPos);
    void updateShaderDropdown();

    // Getter function
    MaterialWrapper* getActiveMaterial() { return mpMaterial; }

    // Override functions (UIWindow)
    void OpenWindow() override;
    void CloseWindow() override;
    void ResizeWindow() override;
    void DrawWindow(GraphicsRenderer* renderer) override;

    // Override functions (EventListener)
    void handleEvent(const Event& event) override;

private:
    MaterialWrapper* mpMaterial = nullptr; // DOES NOT OWN, DO NOT DEALLOCATE

    // Variables for editting uniforms/materials
    const std::vector<std::string> UNIFORM_OPTIONS =
    {
        "int",
        "float",
        "float2",
        "float3",
        "float4",
        "color",
    };
    std::vector<int*> mpUniformTypes;
    std::vector<Uniform*> mpUniforms;
    ShaderDropdown* mpShaderDropdown = nullptr;
    bool mIsEditing = false;

    // Private function for adding events to listen to
    void addEvents();
};

#endif // !MATERIAL_WINDOW
