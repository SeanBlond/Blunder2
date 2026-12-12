#include "CameraWindow.h"

// Element function definitions
void CameraWindow::createElements()
{
    // Remove all previous elements
    removeAllElements();

    // Adding a float3 entry for the color
    addElement(new Float3Entry(UIQuad(), "Color", &(Behavior::mCamera.mBackgroundColor)));

    // Adding a float2 entry for the position
    addElement(new Float2Entry(UIQuad(), "Position", &(Behavior::mCamera.mPosition)));

    // Adding a float entry for the scale
    addElement(new FloatEntry(UIQuad(), "Scale", &(Behavior::mCamera.mScale)));

    // Adding a float entry for the rotation
    addElement(new FloatEntry(UIQuad(), "Rotation", &(Behavior::mCamera.mRotation)));

    // Sizing the elements
    updateElementPositions();
}
void CameraWindow::updateElementPositions()
{
    // Making Renderer & UI scale more accessible
    GraphicsRenderer* renderer = GraphicsDevice::getInstance()->getRenderer();
    float uiScale = renderer->getUIScale();

    // Determining the size of the elements
    smath::vec2 elementSize = smath::vec2(
        mPosition.getWidth() - 20 * uiScale,
        40 * uiScale
    );

    // Determining the starting y position of the component groups
    float yPos = 10 * uiScale + mPosition.getYOffset();

    // Looping through each element and updating it's position
    for (UIElement* element : mpElements)
    {
        // Setting the quad
        element->setQuad(UIQuad(
            smath::vec2(uiScale * 10 + mPosition.getXOffset(), yPos),
            elementSize
        ));

        // Incrementing yPos
        yPos += elementSize.y + uiScale * 5;

        // Updating the interactable
        element->generateInteractable();
    }
}

// Override function definitions (UIWindow)
void CameraWindow::OpenWindow()
{
    // Creating the elements
    createElements();
}
void CameraWindow::CloseWindow()
{

}
void CameraWindow::ResizeWindow()
{
    // Updating the positions of the elements
    updateElementPositions();
}
void CameraWindow::DrawWindow(GraphicsRenderer* renderer)
{
    // Setting the viewport
    renderer->setNewViewport(mPosition.getRect());

    // Drawing the background 
    renderer->addRectangle(mPosition.getRect(), 0.0f, smath::Color(0.25f));

    // Drawing a background to the elements
    renderer->addRectangle(
        {
            renderer->getUIScale() * 5 + mPosition.getXOffset(), renderer->getUIScale() * 5 + mPosition.getYOffset(),
            mPosition.getWidth() - (renderer->getUIScale() * 10), mPosition.getHeight() - (renderer->getUIScale() * 10)
        },
        0.01f, smath::Color(0.2f)
    );

    // Drawing each element
    for (UIElement* element : mpElements)
    {
        element->drawElement(renderer, 0.01f);
    }
}