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
    successfulInit &= ResourceManager::createInstance()->init(PROJECT_ROOT);
    successfulInit &= mInputSystem.init();
    successfulInit &= Behavior::mInput.init();
    successfulInit &= mSceneManager.init();
    successfulInit &= mUniversalKeyMap.init(UNIVERSAL_KEYMAP_FILE);

    // Setting the information of the game object buffer
    GraphicsDevice::getInstance()->getRenderer()->getGameObjectBuffer()->setSceneManager(&mSceneManager);

    // Initializing the windows
    successfulInit &= mWindowManager.init(width, height);

    // Loading in the scene
    SceneLoader::loadScene(&mSceneManager, ResourceManager::getInstance()->getSceneFilepath());

    // Setting the scene manager reference in the hierarchy window
    mWindowManager.getHierarchy()->setSceneManager(&mSceneManager);
    mWindowManager.getComponent()->setSceneManager(&mSceneManager);

    // Returning false if failed to init
    if (!successfulInit)
        return false;

    // Setting up events to listen for 
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_CLOSE, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_SAVE, this);
    EventSystem::getInstance()->addListener(EVENT_WINDOW_RESIZE, this);
    EventSystem::getInstance()->addListener(EVENT_CHANGE_ACTIVE_OBJECT, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_FOCUS_ON_ACTIVE_OBJECT, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_TOGGLE_SCENE_RUNNING, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_TOGGLE_SCENE_PAUSED, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_MATERIAL_OPEN, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_CREATE_ACTIVE_MATERIAL_SHADERCODE, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_ADD_OBJECT, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_REMOVE_OBJECT, this);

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

        // Updating the graphics device time
        GraphicsDevice::getInstance()->mTime.UpdateTime();

        // Updating Scene
        mSceneManager.UpdateScene();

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
        // Saving the scene to the designated path
        SceneLoader::saveScene(&mSceneManager, ResourceManager::getInstance()->getSceneFilepath());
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
    else if (event.getType() == EVENT_CHANGE_ACTIVE_OBJECT)
    {
        // Casting the event to be a window resiae event
        GameObjectEvent castEvent = static_cast<const GameObjectEvent&>(event);

        // Setting the new active object in the project manager
        if (mSceneManager.getSceneRunning())
            mSceneManager.setRuntimeActiveObject(castEvent.getObject());
        else
            mSceneManager.setActiveObject(castEvent.getObject());

        // Updating the active object in the component & hierarchy windows
        mWindowManager.getComponent()->updateActiveObject();
    }
    else if (event.getType() == EVENT_SOFTWARE_FOCUS_ON_ACTIVE_OBJECT)
    {
        // Getting the active object
        GameObject* activeObject = mSceneManager.getActiveObject()->getObject();

        // If there is no active object, do nothing
        if (!activeObject)
            return;

        // Setting the viewport position and scale
        mWindowManager.getViewport()->setViewPosition(activeObject->getObjectData()->mTransform.mPosition);
        mWindowManager.getViewport()->setViewScale(abs(activeObject->getObjectData()->mTransform.mScale.x) * 0.5f + 2);
    }
    else if (event.getType() == EVENT_SOFTWARE_TOGGLE_SCENE_RUNNING)
    {
        // Changing what to do depending on whether the scene is running
        if (mSceneManager.getSceneRunning())
        {
            // Stopping the scene
            mSceneManager.EndScene();
        }
        else
        {
            // Updating the behavior material map
            ResourceManager::getInstance()->getMaterialManager()->updateBehaviorMaterialMap();

            // Starting the scene
            mSceneManager.StartScene();
        }

        // Updating the hierarchy and component windows
        mWindowManager.getHierarchy()->updateRootObject();
        mWindowManager.getComponent()->updateActiveObject();
    }
    else if (event.getType() == EVENT_SOFTWARE_TOGGLE_SCENE_PAUSED)
    {
        // Toggling the scene pause
        mSceneManager.ToggleScenePause();
    }
    else if (event.getType() == EVENT_SOFTWARE_MATERIAL_OPEN)
    {
        // Casting the event
        const IntValueEvent castEvent = static_cast<const IntValueEvent&>(event);

        // Getting the material
        MaterialWrapper* newMaterial = ResourceManager::getInstance()->getMaterial(castEvent.getIntValue());

        // Setting the new active material
        mWindowManager.getMaterial()->changeMaterial(newMaterial);

        // Opening the material window
        mWindowManager.getRootWindow()->getRightWindow()->setWindowIndex(1);
    }
    else if (event.getType() == EVENT_SOFTWARE_CREATE_ACTIVE_MATERIAL_SHADERCODE)
    {
        // Checking if there is a material being referenced
        if (!mWindowManager.getMaterial()->getActiveMaterial())
            return; // No material, return out

        // Creating a new shader from the material manager
        uint16_t materialKey = mWindowManager.getMaterial()->getActiveMaterial()->getMaterial()->getKey();
        ResourceManager::getInstance()->getMaterialManager()->createMaterialShadercode(materialKey);

        // Telling the resource window to focus on the new object
        mWindowManager.getResource()->changeState(ResourceWindow::EXPLORER_SHADERS);
    }
    else if (event.getType() == EVENT_SOFTWARE_ADD_OBJECT)
    {
        // Casting the event
        GameObjectEvent castEvent = static_cast<const GameObjectEvent&>(event);

        // If the object is null, do nothing
        if (!castEvent.getObject())
            return;

        // Adding a blank object child
        GameObject* newObject = mSceneManager.createGameObject("New Object");
        newObject->setParent(castEvent.getObject());

        // Updating the hierarchy UI
        mWindowManager.getHierarchy()->generateHierarchyGroups();
    }
    else if (event.getType() == EVENT_SOFTWARE_REMOVE_OBJECT)
    {
        // Casting the event
        GameObjectEvent castEvent = static_cast<const GameObjectEvent&>(event);

        // If the object is null, do nothing
        if (!castEvent.getObject())
            return;

        // Removing the object
        mSceneManager.removeObject(castEvent.getObject());

        // Updating the hierarchy UI
        mWindowManager.getHierarchy()->generateHierarchyGroups();
    }
}