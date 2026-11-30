#include "Blunder.h"

// Setting the mpInstance to be null
Blunder* Blunder::mpInstance = nullptr;

// Singleton Instance Functions Definitions
Blunder* Blunder::createInstance()
{
    // If the instance already exists, destroy it so it can be recreated
    if (mpInstance)
        destroyInstance();

    // Creating the instance
    mpInstance = new Blunder();

    // Returning the instance
    return mpInstance;
}
Blunder* Blunder::getInstance()
{
    // Creating the instance if it's not already
    if (!mpInstance)
        createInstance();

    // Returning the instance
    return mpInstance;
}
void Blunder::destroyInstance()
{
    // Deleting the instance and setting it to null
    delete mpInstance;
    mpInstance = nullptr;
}

// Management Functions Definitions
bool Blunder::init(const unsigned int& width, const unsigned int& height)
{
    // Creating the event system
    EventSystem::createInstance();

    // Initializing the various managers (that need to be initialized)
    bool successfulInit = true;
    successfulInit &= GraphicsDevice::createInstance()->init(
        width, height, "Blunder2 - v0.1", 
        UI_TEXTURE_ATLAS_COORDS, UI_TEXTURE_ATLAS_IMAGE, TEXT_TEXTURE_ATLAS_COORDS, TEXT_TEXTURE_ATLAS_IMAGE);
    successfulInit &= ShaderCross::createInstance()->init();
    successfulInit &= ResourceManager::createInstance()->init();
    successfulInit &= mInputSystem.init();
    successfulInit &= Behavior::mInput.init();
    successfulInit &= mProjectManager.init();
    successfulInit &= mRecentProjectManager.init(RECENT_PROJECTS_FILE);
    successfulInit &= mUniversalKeyMap.init(UNIVERSAL_KEYMAP_FILE);
    successfulInit &= mWindowManager.init(width, height);

    // Setting the root object of the hierarchy window
    mWindowManager.getHierarchy()->setRootObject(mProjectManager.getRootObject());

    // Temporarily setting the material for the material window
    mWindowManager.getMaterial()->changeMaterial(ResourceManager::getInstance()->getMaterial(4097));

    // Setting the information of the game object buffer
    GraphicsDevice::getInstance()->getRenderer()->getGameObjectBuffer()->setGameObjectManager(mProjectManager.getGameObjectManager());

    // Returning false if failed to init
    if (!successfulInit)
        return false;

    // Setting up events to listen for 
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_CLOSE, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_SAVE, this);
    EventSystem::getInstance()->addListener(EVENT_WINDOW_RESIZE, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_PROJECT_OPEN, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_CREATE_NEW_PROJECT, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_SET_ROOT_WINDOW, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_CLOSE_PROJECT, this);
    EventSystem::getInstance()->addListener(EVENT_CHANGE_ACTIVE_OBJECT, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_FOCUS_ON_ACTIVE_OBJECT, this);

    // Returning true for succesful initiailization
    return true;
}
void Blunder::runLoop()
{
    // Updating the running bool
    mRunning = true;

    // Actual software loop
    while (mRunning)
    {
        // Updating Input
        mInputSystem.updateInput();
        Behavior::mInput.updateKeyState();
        Behavior::mInput.updateMouseState();

        // Updating Object Behaviors
        mProjectManager.getGameObjectManager()->BehaviorUpdate();

        // Drawing Windows
        mWindowManager.drawWindows(GraphicsDevice::getInstance()->getRenderer());

        // Drawing the Graphics Renderer
        GraphicsDevice::getInstance()->getRenderer()->drawBuffers();
    }
}
void Blunder::cleanup()
{

}

// Event Handling Function
void Blunder::handleEvent(const Event& event)
{
    // Doing different things based on the event type
    if (event.getType() == EVENT_SOFTWARE_CLOSE)
    {
        // Closing out of the software
        mRunning = false;
    }
    else if (event.getType() == EVENT_SOFTWARE_SAVE)
    {
        // Saving the project
        mProjectManager.saveProject();
    }
    else if (event.getType() == EVENT_WINDOW_RESIZE)
    {
        // Casting the event to be a window resiae event
        WindowResizeEvent castEvent = static_cast<const WindowResizeEvent&>(event);

        // Resizing the UI Windows
        mWindowManager.updateWindows(castEvent.getSize());

        // Updating the Graphics Device dimensions
        GraphicsDevice::getInstance()->setDisplayDimensions(castEvent.getSize());

        // Udpating the renderer depth texture
        GraphicsDevice::getInstance()->getRenderer()->updateDepthTexture(castEvent.getSize());
    }
    else if (event.getType() == EVENT_SOFTWARE_PROJECT_OPEN)
    {
        // Casting the event to the propper type
        IntValueEvent castEvent = static_cast<const IntValueEvent&>(event);

        // Opening a project with the included index
        //openProjectFromIndex(castEvent.getIntValue());
    }
    else if (event.getType() == EVENT_SOFTWARE_SET_ROOT_WINDOW)
    {
        // Casting the event to the propper type
        RootWindowChangeEvent castEvent = static_cast<const RootWindowChangeEvent&>(event);

        // Calling the change window function and passing through the option
        mWindowManager.changeRootWindow(castEvent.getWindowOption());
    }
    else if (event.getType() == EVENT_SOFTWARE_CREATE_NEW_PROJECT)
    {
        // TODO: Check if any photos are being dragged in

        // Creating the new project
        //createNewProject();
    }
    else if (event.getType() == EVENT_SOFTWARE_CLOSE_PROJECT)
    {
        // Only closing if there's an active project
        if (!mProjectManager.getProjectActive())
            return;

        // Closing the project
        mProjectManager.closeProject();

        // Resetting back to the load project window
        mWindowManager.changeRootWindow(WINDOW_PROJECT_LOADER);
    }
    else if (event.getType() == EVENT_CHANGE_ACTIVE_OBJECT)
    {
        // Casting the event to be a window resiae event
        ActiveObjectChangeEvent castEvent = static_cast<const ActiveObjectChangeEvent&>(event);

        // Setting the new active object in the project manager
        mProjectManager.getGameObjectManager()->setActiveObject(castEvent.getNewObject());
        
        // Updating the active object in the component and hierarchy window
        mWindowManager.getHierarchy()->setActiveObject(castEvent.getNewObject());
        mWindowManager.getComponents()->updateGameObject(castEvent.getNewObject());
    }
    else if (event.getType() == EVENT_SOFTWARE_FOCUS_ON_ACTIVE_OBJECT)
    {
        // Getting the active object
        GameObject* activeObject = mProjectManager.getGameObjectManager()->getActiveObject();

        // Setting the viewport position and scale
        mWindowManager.getViewport()->setViewPosition(activeObject->getObjectData()->mTransform.mPosition);
        mWindowManager.getViewport()->setViewScale(abs(activeObject->getObjectData()->mTransform.mScale.x) * 0.5f + 2);
    }
}