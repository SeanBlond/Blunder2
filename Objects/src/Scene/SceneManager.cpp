#include "SceneManager.h"

// Data Management functions
bool SceneManager::init()
{
    // Setting the behavior scene manager
    Behavior::mpSceneManager = this;

    // Adding a test object
    GameObject* newObject1 = createGameObject("Bird Spawner", smath::transform2D(smath::vec2(0, -3), 0, 0.0f, smath::vec2(0.1f)));
    GameObject* newObject2 = createGameObject("Player", smath::transform2D(smath::vec2(0, 4), 0, 0.0f, smath::vec2(1, 2)));
    newObject1->setMaterialKey(0x1001u);

    // Returning true for a succesful initialization
    return true;
}
void SceneManager::cleanup()
{
    // Cleaning up destroyed objects
    cleanupDestroyedObjects();

    // Deleting all game objects
    removeAllObjects();
}


// Scene function definitions
void SceneManager::StartScene()
{
    // If scene is already running, do nothing 
    if (mSceneRunning)
        return;

    // Setting scene running to be false
    mSceneRunning = true;

    // Initializaing behavior time
    Behavior::mTime.init();

    // Storing the number of objects at the beginning of the start so newly created ones aren't started when they might not be ready yet
    size_t count = mpObjects.size();
    for (size_t i = 0; i < count; ++i)
    {
        // Only start objects that aren't marked to be destroyed
        if (!mpObjects[i]->getDestroyed())
        {
            mpObjects[i]->startObject();
        }
    }
}
void SceneManager::UpdateScene()
{
    // If scene is not running or paused, do nothing
    if (!mSceneRunning || mScenePaused)
        return;

    // Updating Behavior Time
    Behavior::mTime.UpdateTime();

    // Storing the number of objects at the beginning of the frame so newly created ones aren't updated at creation
    size_t count = mpObjects.size();
    for (size_t i = 0; i < count; ++i)
    {
        // Only update objects that aren't marked to be destroyed
        if (!mpObjects[i]->getDestroyed())
        {
            mpObjects[i]->updateObject();
        }
    }

    // Calling the cleanup function for destroyed objets
    cleanupDestroyedObjects();
}
void SceneManager::PauseScene()
{
    // Pausing behavior time
    Behavior::mTime.Pause();

    // Set scene paused to be true
    mScenePaused = true;
}
void SceneManager::UnpauseScene()
{
    // Unpausing behavior time
    Behavior::mTime.Unpause();

    // Set scene paused to be false
    mScenePaused = false;
}
void SceneManager::ToggleScenePause()
{
    // Toggling the scene pause based on value
    if (mScenePaused)
        UnpauseScene();
    else
        PauseScene();
}
void SceneManager::EndScene()
{
    // If scene is already ended, do nothing 
    if (!mSceneRunning)
        return;

    // Setting scene running to be false
    mSceneRunning = false;

    // Looping through all objects and calling their end function
    for (const auto& object : mpObjects)
    {
        object->endObject();
    }

    // TODO: Implement storing initial game objects so the ones created/destroyed during runtime are reset
}

// GameObject Creation/Addition/Removal
GameObject* SceneManager::createGameObject(std::string name, smath::transform2D transform)
{
    // Creating a unique game object and storing its pointer
    std::unique_ptr<GameObject> newObject = std::make_unique<GameObject>(name, transform);
    GameObject* objectPtr = newObject.get();

    // Appending the new object to the vector
    mpObjects.push_back(std::move(newObject));

    // Setting the game objects parent to be the root
    objectPtr->setParent(&mRootObject);

    // Returning the new object's pointer
    return objectPtr;
}
void SceneManager::removeAllObjects()
{
    // Clearing the vector
    mpObjects.clear();
}
void SceneManager::cleanupDestroyedObjects()
{
    // Looping through every objects and checking if it is destroyed
    for (const auto& object : mpObjects)
    {
        // If destroyed, unlink parent
        if (object->getDestroyed())
        {
            GameObject* parent = object->getParent();

            // Only unlink the child if the parent (if it exists) isn't also destroyed
            if (parent && !(parent->getDestroyed()))
            {
                parent->removeChild(object.get());
            }
        }
    }

    // Erasing all objects marked for deletion
    std::erase_if(
        mpObjects,
        [](const std::unique_ptr<GameObject>& object) 
        {
            return object->getDestroyed();
        }
    );
}