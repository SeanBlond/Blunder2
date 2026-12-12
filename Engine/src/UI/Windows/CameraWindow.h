#ifndef CAMERA_WINDOW
#pragma once

#include <Objects/Objects.h>
#include "../UIWindows.h"

class CameraWindow : public UIWindow
{
public:
    // Constructor(s)
    CameraWindow(float width, float height, float xoffset, float yoffset)
        : UIWindow(width, height, xoffset, yoffset, "Camera") {}
    CameraWindow()
        : UIWindow(0, 0, 0, 0, "Camera") {}
    ~CameraWindow() {}

    // Element functions
    void createElements();
    void updateElementPositions();

    // Override functions (UIWindow)
    void OpenWindow() override;
    void CloseWindow() override;
    void ResizeWindow() override;
    void DrawWindow(GraphicsRenderer* renderer) override;

private:
};

#endif // !CAMERA_WINDOW
