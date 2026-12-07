#ifndef RESOURCE_WINDOW
#pragma once

#include "../UIWindows.h"

class ResourceWindow : public UIWindow, public EventListener
{
public:
    // enum for storing current state
    enum ExplorerState { EXPLORER_BASE, EXPLORER_SHADERS, EXPLORER_MATERIALS };
    
    // Constructor(s)
    ResourceWindow(float width, float height, float xoffset, float yoffset)
        : UIWindow(width, height, xoffset, yoffset, "Resources") { addEvents(); }
    ResourceWindow()
        : UIWindow(0, 0, 0, 0, "Resources") { addEvents(); }

    // Event listener spawning function
    void addEvents();

    // Change State Function
    void changeState(ExplorerState state);

    // Override functions (UIWindow)
    void OpenWindow() override;
    void CloseWindow() override;
    void ResizeWindow() override;
    void DrawWindow(GraphicsRenderer* renderer) override;

    // Override functions (EventListener)
    void handleEvent(const Event& event);

private:
    ExplorerState mState = EXPLORER_BASE;
    UIQuad mExplorerQuad;
    UIResource* mpSelectedResource = nullptr; // DOES NOT OWN, DO NOT DEALLOCATE

    // Private functions for spawning explorer states
    void createBaseFolders();
    void createShaderElements();
    void createMaterialElements();
};

#endif // !RESOURCE_WINDOW