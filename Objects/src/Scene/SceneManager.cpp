#include "SceneManager.h"

// Data Management functions
bool SceneManager::init()
{
    // Setting the behavior scene manager
    Behavior::mpSceneManager = this;

    // Returning true for a succesful initialization
    return true;
}
void SceneManager::cleanup()
{
    // Cleaning up destroyed objects
    cleanupDestroyedObjects();

    // Deleting all game objects
    removeAllObjects();
    clearRuntimeObjects();
}


// Scene function definitions
void SceneManager::StartScene()
{
    // If scene is already running, do nothing 
    if (mSceneRunning)
        return;

    // Setting scene running to be false
    mSceneRunning = true;

    // Generating the runtime objects
    generateRuntimeObjects();

    // Initializaing behavior time
    Behavior::mTime.init();

    // Storing the number of objects at the beginning of the start so newly created ones aren't started when they might not be ready yet
    size_t count = mpRuntimeObjects.size();
    for (size_t i = 0; i < count; ++i)
    {
        // Only start objects that aren't marked to be destroyed
        if (!mpRuntimeObjects[i]->getDestroyed())
        {
            mpRuntimeObjects[i]->startObject();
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
    size_t count = mpRuntimeObjects.size();
    for (size_t i = 0; i < count; ++i)
    {
        // Only update objects that aren't marked to be destroyed
        if (!mpRuntimeObjects[i]->getDestroyed())
        {
            mpRuntimeObjects[i]->updateObject();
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
    for (const auto& object : mpRuntimeObjects)
    {
        object->endObject();
    }

    // Clearing out the runtime objects
    clearRuntimeObjects();
}
void SceneManager::UpdateScreenSize(const smath::vec2& size)
{
    // Setting the size
    mScreenSize = size;

    // Updating the behaviro camera aspect ratio
    Behavior::mCamera.setAspectRatio(mScreenSize);
}

// Getter Definitions
bool SceneManager::getRuntimeObjectsChanged()
{ 
    // This is really poor design, but I'm too stubborn to add the Event system to the object library, so womp womp
    
    // If runtime objects has changed, set it back to false then return true
    if (mRuntimeObjectsChanged)
    {
        mRuntimeObjectsChanged = false;
        return true;
    }

    // Otherwise, return false
    return false;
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
void SceneManager::removeObject(GameObject* deleteObject)
{
    // Searching through the vector until the object is found (or isn't)
    for (int i = mpObjects.size() - 1; i >= 0; i--)
    {
        // Defining the object
        GameObject* object = mpObjects[i].get();

        // Checking if the object is the one to be deleted
        if (object == deleteObject)
        {
            // Checking if the active object is being deleted
            if (object == mpActiveObject.getObject())
                mpActiveObject.deleteObject();

            // Updating the hierarchy
            object->setParent(nullptr);

            // Erasing the object
            mpObjects.erase(mpObjects.begin() + i);
        }
    }
}
void SceneManager::removeAllObjects()
{
    // Clearing the vector
    mpObjects.clear();

    // Resetting the children count of the root object
    mRootObject.mpChildren.clear();
}
void SceneManager::cleanupDestroyedObjects()
{
    // Looping through every objects and checking if it is destroyed
    for (const auto& object : mpRuntimeObjects)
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
    for (int i = mpRuntimeObjects.size() - 1; i > 0; i--)
    {
        if (mpRuntimeObjects[i]->getDestroyed())
        {
            // Checking if the active object is being deleted
            if (mpRuntimeObjects[i].get() == mpRuntimeActiveObject.getObject())
                mpRuntimeActiveObject.deleteObject();

            // Erasing the object
            mpRuntimeObjects.erase(mpRuntimeObjects.begin() + i);

            // Marking objects as having changed
            mRuntimeObjectsChanged = true;
        }
    }
}

// Runtime Object Function definitions
GameObject* SceneManager::convertToRuntimeObject(const GameObject* refObject)
{
    // Creating a unique game object from the data of the referenced objecet
    std::unique_ptr<GameObject> newObject = std::make_unique<GameObject>(*refObject);
    GameObject* objectPtr = newObject.get();

    // Appending the new object to the vector
    mpRuntimeObjects.push_back(std::move(newObject));

    // Setting the game objects parent to be the root
    objectPtr->mpParent = nullptr;
    objectPtr->setParent(&mRuntimeRootObject);

    // Clearing reference to non-runtime children
    objectPtr->mpChildren.clear();

    // Copying behavior data
    if (refObject->mpObjectBehavior)
    {
        objectPtr->mpObjectBehavior = refObject->mpObjectBehavior->clone();
        objectPtr->mpObjectBehavior->mpObject = objectPtr;
    }
    else
        objectPtr->mpObjectBehavior = nullptr;

    // Looping through the non-runtime children and creating runtime versions of them
    for (GameObject* child : refObject->mpChildren)
    {
        // Creating the runtime object
        GameObject* runtimeChild = convertToRuntimeObject(child);

        // Setting the runtime child to have this object as a parent
        runtimeChild->setParent(objectPtr);
    }

    // Checking if the newly created object should be the active object
    if (refObject == mpActiveObject.getObject())
    {
        mpRuntimeActiveObject = objectPtr;
    }

    // Returning the new object's pointer
    return objectPtr;
}
void SceneManager::generateRuntimeObjects()
{
    // Clearing runtime objects first
    clearRuntimeObjects();

    // Looping through each root object child and creating runtime objects from them and their children
    for (int i = 0; i < mRootObject.getChildrenCount(); i++)
    {
        convertToRuntimeObject(mRootObject.getChildAtIndex(i));
    }
}
void SceneManager::clearRuntimeObjects()
{
    // Clearing the runtime objects vector
    mpRuntimeObjects.clear();

    // Resetting the children count of the root object
    mRuntimeRootObject.mpChildren.clear();
}
GameObject* SceneManager::createRuntimeGameObject(std::string name, smath::transform2D transform)
{
    // Creating a unique game object and storing its pointer
    std::unique_ptr<GameObject> newObject = std::make_unique<GameObject>(name, transform);
    GameObject* objectPtr = newObject.get();

    // Appending the new object to the vector
    mpRuntimeObjects.push_back(std::move(newObject));

    // Setting the game objects parent to be the root
    objectPtr->setParent(&mRuntimeRootObject);

    // Marking objects as having changed
    mRuntimeObjectsChanged = true;

    // Returning the new object's pointer
    return objectPtr;
}

// Collision Detection (very very simple)
//std::vector<GameObject*> SceneManager::checkForCollision(GameObject* origin)
//{
//    // Defining the collision result vector
//    std::vector<GameObject*> collisions;
//
//    // Checking if the origin object is null
//    if (!origin)
//        return collisions;
//
//    // Looping through every game object and checking for a collision
//    for (const auto& objectPtr : mpRuntimeObjects)
//    {
//        // Getting the objects
//        GameObject* object = objectPtr.get();
//
//        // If the object is null, skip
//        if (!object)
//            continue;
//
//        // Checking for collision between the two transforms
//
//    }
//
//    return {};
//}
//std::vector<GameObject*> SceneManager::checkForCollisionWithName(GameObject* origin, const std::string& targetName)
//{
//    return {};
//}