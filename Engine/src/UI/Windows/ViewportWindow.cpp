#include "ViewportWindow.h"

// Data management function definitions
void ViewportWindow::addEvents()
{
	// Adding the necessary events
	EventSystem::getInstance()->addListener(EVENT_MOUSE_SCROLL, this);
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_VIEWPORT_RESET, this);
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_VIEWPORT_BEHAVIOR_CAMERA, this);
}
smath::vec2 ViewportWindow::getRelativePosition(smath::vec2 pos)
{
    // Getting the position relative to the view quad
    smath::vec2 relPos = (pos - mViewQuad.getPosition()) / (mViewQuad.getSize()) * 2.0f - 1.0f;

    // Converting the view quad relative position to coordinates in the game
    smath::vec2 viewScale = smath::vec2(1.0f, 1.0f / mViewQuad.getAspectRatio()) * calculateViewportScale();
    smath::vec2 worldPos = relPos * viewScale;

    // Returning the properly found position
    return worldPos;
}
void ViewportWindow::setViewScale(const float& scale)
{
    // Reversing the scale to be a scale value
    float value = log10(scale);
    mViewportScaleValue = value;
}

// Element related functions
void ViewportWindow::createElements()
{
    // Deleting old elements
    removeAllElements();

    // Toggle for starting/stopping the scene
    addElement(new ImageToggle(
        UIQuad(
            mViewTopQuad.TopLeft(),
            smath::vec2(mViewTopQuad.h)
        ),
        &mSceneRunning,
        "Stop_Button", "Play_Button",
        new Event(EVENT_SOFTWARE_TOGGLE_SCENE_RUNNING)
        ));

    // Toggle for pausing the scene
    addElement(new ImageToggle(
        UIQuad(
            mViewTopQuad.TopLeft() + smath::vec2(mViewTopQuad.h, 0.0f),
            smath::vec2(mViewTopQuad.h)
        ),
        &mScenePaused,
        "Unpause_Button", "Pause_Button",
        new Event(EVENT_SOFTWARE_TOGGLE_SCENE_PAUSED)
        ));

    // Toggle for using behavior camera view
    addElement(new ImageButton(
        UIQuad(
            mViewTopQuad.TopRight() - smath::vec2(mViewTopQuad.h, 0.0f),
            smath::vec2(mViewTopQuad.h)
        ),
        "Camera_Button",
        new Event(EVENT_SOFTWARE_VIEWPORT_BEHAVIOR_CAMERA)
        ));

    // Toggle for using resetting camera view
    addElement(new ImageButton(
        UIQuad(
            mViewTopQuad.TopRight() - smath::vec2(mViewTopQuad.h * 2, 0.0f),
            smath::vec2(mViewTopQuad.h)
        ),
        "Reset_Button",
        new Event(EVENT_SOFTWARE_VIEWPORT_RESET)
        ));

    // Creating the viewport scroller
    addElement(new ViewportScroller(mViewQuad, this));
}

// Override functions (UIWindow)
void ViewportWindow::OpenWindow()
{
    // Creating elements
    createElements();
}
void ViewportWindow::CloseWindow() 
{
    // Does nothing yet
}
void ViewportWindow::ResizeWindow() 
{
	// Making renderer easily accesible
	GraphicsRenderer* renderer = GraphicsDevice::getInstance()->getRenderer();

    // Determing display quad
    mViewQuad = UIQuad(
        renderer->getUIScale() * 5 + mPosition.getXOffset(),
        renderer->getUIScale() * 50 + mPosition.getYOffset(),
        mPosition.getWidth() - (renderer->getUIScale() * 10),
        mPosition.getHeight() - (renderer->getUIScale() * 55)
    );

    mViewTopQuad = UIQuad(
        renderer->getUIScale() * 5 + mPosition.getXOffset(),
        renderer->getUIScale() * 5 + mPosition.getYOffset(),
        mPosition.getWidth() - (renderer->getUIScale() * 10),
        renderer->getUIScale() * 40
    );

    // Setting the size of the game objecet display
	renderer->getGameObjectBuffer()->updateTextureSize(smath::ivec2((int)mViewQuad.w, (int)mViewQuad.h));

    // Recreating elements
    createElements();
}
void ViewportWindow::DrawWindow(GraphicsRenderer* renderer) 
{
	// Setting the viewport
	renderer->setNewViewport(mPosition.getRect());

	// Drawing the background 
	renderer->addRectangle(mPosition.getRect(), 0.0f, smath::Color(0.25f));

	// Setting the draw position of the viewport
	renderer->getGameObjectBuffer()->getCamera()->mScale = calculateViewportScale();
	renderer->getGameObjectBuffer()->getCamera()->mPosition = smath::vec2(0) - mViewportPosition;
	renderer->getGameObjectBuffer()->setDisplayPosition(mViewQuad.getSDL_FRect(), 0.02f);

    // Drawing the elements
    for (UIElement* element : mpElements)
    {
        element->drawElement(renderer, 0.03f);
    }
}

// Override functions (EventListener)
void ViewportWindow::handleEvent(const Event& event)
{
    // Ensuring the event type is correct
    if (event.getType() == EVENT_MOUSE_SCROLL)
    {
        // Casitng the event
        MouseScrollEvent castEvent = static_cast<const MouseScrollEvent&>(event);

        // Checking if the event happens within the window bounds
        if (!checkUICollision(castEvent.getPosition(), mPosition.getRect()))
            return;

        // Checking if the scroll event should be a pan or zoom
        if (std::fmodf(castEvent.getScroll().x, 1.0f) != 0.0f || std::fmodf(castEvent.getScroll().y, 1.0f) != 0.0f)
        {
            // Scroll values have fractions, thus they are qualified as panning
            mViewportPosition += castEvent.getScroll() * smath::vec2(1, -1) * (1.0f / calculateViewportScale());
        }
        else
        {
            // Zooming in on the mouse pos
            smath::vec2 mouseBeforePos = getRelativePosition(castEvent.getPosition()) + mViewportPosition;
            mViewportPosition = mouseBeforePos;
            mViewportScaleValue -= castEvent.getScroll().y * mSensitivity;

            // Changing the offset so the highlighted spot stays at the same pos of the mouse
            smath::vec2 mouseAfterPos = getRelativePosition(castEvent.getPosition());
            mViewportPosition = mouseBeforePos - mouseAfterPos;
        }
    }
    else if (event.getType() == EVENT_SOFTWARE_VIEWPORT_RESET)
    {
        // Resetting the viewport
        mViewportScaleValue = 1.0f;
        mViewportPosition = smath::vec2(0);
    }
    else if (event.getType() == EVENT_SOFTWARE_VIEWPORT_BEHAVIOR_CAMERA)
    {
        // Resetting the viewport
        mViewportScaleValue = log10(Behavior::mCamera.mScale);
        mViewportPosition = Behavior::mCamera.mPosition * smath::vec2(1, -1);
    }
}
float ViewportWindow::calculateViewportScale()
{
    // Running the mViewportScaleValue through the function f(x) = 10^x
    float outputScale = pow(10.0f, mViewportScaleValue);
    return outputScale;
}