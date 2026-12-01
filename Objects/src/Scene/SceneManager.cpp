#include "SceneManager.h"

// Data Management functions
bool SceneManager::init()
{
    // Adding a few game objects
    GameObject* newObject1 = createGameObject("Test 1", smath::transform2D(smath::vec2(0, 0), 0, 0.0f, smath::vec2(2)));
    GameObject* newObject2 = createGameObject("Test 2", smath::transform2D(smath::vec2(2, 0), 0, 0.0f, smath::vec2(1.5f, 1.0f)));
    GameObject* newObject3 = createGameObject("Test 3", smath::transform2D(smath::vec2(0, 2), 0, 0.0f, smath::vec2(1.0f, 1.5f)));

    newObject2->setParent(newObject1);
    newObject3->setParent(newObject1);

    newObject1->getObjectData()->mMaterialKey = 0x1001u;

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

// Behavior Management Functions
void SceneManager::StartBehaviors()
{
    // Initializing Behavior Time
    Behavior::mTime.init();

    // Looping through all objects and calling their behavior's start function
    for (const auto& object : mpObjects)
    {
        object->getBehavior()->Start();
    }
}
void SceneManager::UpdateBehaviors()
{
    // Updating Behavior Time
    Behavior::mTime.UpdateTime();

    // Storing the number of objects at the beginning of the frame so newly created ones aren't updated at creation
    size_t count = mpObjects.size();
    for (size_t i = 0; i < count; ++i)
    {
        // Only update objects that aren't marked to be destroyed
        if (!mpObjects[i]->getDestroyed())
        {
            mpObjects[i]->getBehavior()->Update();
        }
    }

    // Calling the cleanup function for destroyed objets
    cleanupDestroyedObjects();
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