#include "BlunderBuild.h"

// Setting the mpInstance to be null
BlunderBuild* BlunderBuild::mpInstance = nullptr;

// Singleton Instance Functions Definitions
BlunderBuild* BlunderBuild::createInstance()
{
    // If the instance already exists, destroy it so it can be recreated
    if (mpInstance)
        destroyInstance();

    // Creating the instance
    mpInstance = new BlunderBuild();

    // Returning the instance
    return mpInstance;
}
BlunderBuild* BlunderBuild::getInstance()
{
    // Creating the instance if it's not already
    if (!mpInstance)
        createInstance();

    // Returning the instance
    return mpInstance;
}
void BlunderBuild::destroyInstance()
{
    // Deleting the instance and setting it to null
    delete mpInstance;
    mpInstance = nullptr;
}

// Management Functions Definitions
bool BlunderBuild::init(const unsigned int& width, const unsigned int& height)
{
    // Creating the event system
    EventSystem::createInstance();

    // Initializing the various managers (that need to be initialized)
    bool successfulInit = true;
    successfulInit &= GraphicsDevice::createInstance()->init(width, height, Game::GAME_NAME);
    successfulInit &= ShaderCross::createInstance()->init();
    successfulInit &= ResourceManager::createInstance()->init(PROJECT_ROOT);
    successfulInit &= mInputSystem.init();
    successfulInit &= Behavior::mInput.init();
    successfulInit &= mSceneManager.init();
    successfulInit &= mUniversalKeyMap.init(UNIVERSAL_KEYMAP_FILE);

    // Setting the information of the graphics buffer
    GraphicsDevice::getInstance()->getRenderer()->getGameObjectBuffer()->setSceneManager(&mSceneManager);
    GraphicsDevice::getInstance()->getRenderer()->getGameObjectBuffer()->updateTextureSize(smath::ivec2(width, height));
    GraphicsDevice::getInstance()->getRenderer()->getGameObjectBuffer()->setDisplayPosition(smath::vec3(0), smath::vec2((float)width, (float)height));

    // Loading in the scene
    SceneLoader::loadScene(&mSceneManager, ResourceManager::getInstance()->getSceneFilepath());

    // Returning false if failed to init
    if (!successfulInit)
        return false;

    // Setting up events to listen for 
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_CLOSE, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_SAVE, this);
    EventSystem::getInstance()->addListener(EVENT_WINDOW_RESIZE, this);

    // Returning true for succesful initiailization
    return true;
}
void BlunderBuild::runLoop()
{
    // Updating the running bool
    mRunning = true;

    // Updating the behavior material map
    ResourceManager::getInstance()->getMaterialManager()->updateBehaviorMaterialMap();

    // Starting the scene
    mSceneManager.StartScene();

    // Actual software loop
    while (mRunning)
    {
        // Updating Input
        mInputSystem.updateInput();
        Behavior::mInput.updateKeyState();
        Behavior::mInput.updateMouseState();

        // Updating Scene
        mSceneManager.UpdateScene();

        // Drawing the graphics
        GraphicsDevice::getInstance()->getRenderer()->drawBuffers();
    }

    // Ending the scene
    mSceneManager.EndScene();
}
void BlunderBuild::cleanup()
{

}

// Event Handling Function
void BlunderBuild::handleEvent(const Event& event)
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

        // Updating the Graphics Device dimensions
        GraphicsDevice::getInstance()->setDisplayDimensions(castEvent.getSize());

        // Udpating the renderer depth texture
        GraphicsDevice::getInstance()->getRenderer()->updateDepthTexture(castEvent.getSize());
        GraphicsDevice::getInstance()->getRenderer()->getGameObjectBuffer()->updateTextureSize(castEvent.getSize());
        GraphicsDevice::getInstance()->getRenderer()->getGameObjectBuffer()->setDisplayPosition(smath::vec3(0), castEvent.getSize());
    }
}