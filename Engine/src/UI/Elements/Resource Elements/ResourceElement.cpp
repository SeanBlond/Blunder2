#include "ResourceElement.h"

// Override Functions (UIElement)
void UIResource::generateInteractable()
{
    // Delete the old interactable
    delete mpInteractable;

    // Creating the new interactable
    mpInteractable = new QuadInteractable(mQuad.getSDL_FRect());
}
void UIResource::onRelease(MouseClickData clickData)
{
    // Checking if tthere was enough time between the previous click to count as a double-click
    float newClick = (SDL_GetTicksNS() / 1000000000.0f);
    if (newClick - mFirstClickTime <= msDoubleClickLimit)
    {
        // Calling the click action of the child class
        clickAction();
    }
    else
    {
        // Setting new active resource
        EventSystem::getInstance()->fire(ResourceSelectionEvent(this));
    }

    // Storing new time
    mFirstClickTime = newClick;
}
void UIResource::drawElement(GraphicsRenderer* renderer, float layerOffset)
{
    // If the element is selected, draw a surrounding box
    if (mSelected)
        renderer->addRectangleOutline(mQuad.getSDL_FRect(), layerOffset, smath::Color(0.75f), 2.0f);

    // Drawing the element symbol
    drawElementSymbol(renderer, mSymbolQuad, layerOffset + 0.01f);

    // Drawing the text under the symbol
    renderer->addText(mName, mSymbolQuad.BottomCenter(), layerOffset + 0.01f, renderer->getTextSize(TEXT_NORMAL), mQuad.w, smath::Color(1.0f), TEXT_H_CENTER, TEXT_V_TOP);
}

// Function for setting the symbol quad
void UIResource::updateSymbolQuad()
{
    // Getting the renderer
    GraphicsRenderer* renderer = GraphicsDevice::getInstance()->getRenderer();

    // If renderer is invalid, reset quad and return out
    if (!renderer)
    {
        mSymbolQuad = UIQuad();
        return;
    }

    // Otherwise, define new quad size
    float squareSize = mQuad.h - (renderer->getTextSize(TEXT_NORMAL) + renderer->getUIScale() * 10);
    float xOffset = mQuad.x + (mQuad.w - squareSize) * 0.5f;
    mSymbolQuad = UIQuad(
        smath::vec2(xOffset, mQuad.y),
        smath::vec2(squareSize)
    );
}