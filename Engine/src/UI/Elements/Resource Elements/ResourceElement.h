#ifndef RESOURCE_ELEMENT
#pragma once

#include <iostream>
#include <string>

#include "../../UIElement.h"

class UIResource : public UIElement
{
public:
    // Public enum for resource type
    enum UIResourceType
    {
        UI_NONE = -1,
        UI_FOLDER,
        UI_MATERIAL_FILE,
        UI_SHADER_FILE
    };

    // Constructor & Deconstructor
    UIResource(UIQuad quad, std::string name, UIResourceType type) : mName(name), mType(type), UIElement(quad, UI_RESOURCE) { generateInteractable(); updateSymbolQuad(); }
    ~UIResource() {}

    // Override Functions (UIElement)
    void generateInteractable() override;
    void onRelease(MouseClickData clickData) override;
    void drawElement(GraphicsRenderer* renderer, float layerOffset) override;

    // Function for setting the symbol quad
    void updateSymbolQuad();
    
    // Pure virtual functions
    virtual void clickAction() = 0;
    virtual void drawElementSymbol(GraphicsRenderer* renderer, const UIQuad& symbolQuad, const float& layerOffset) = 0;


private:
    UIResourceType mType;
    UIQuad mSymbolQuad;
    inline static float msDoubleClickLimit = 0.5f; // Allows for a 0.5 second delay between double clicks
    float mFirstClickTime = -1.0f;
    std::string mName;
};

#endif // !RESOURCE_ELEMENT