#include "GameObjectManager.h"

// Data management functions
bool GameObjectManager::init()
{
    // Setting the root object to be null
    mpRootObject = new GameObject("ROOT", smath::transform2D(smath::vec2(0, 0), 0, 0.0f, smath::vec2(1)));

    // Adding a few game objects
    GameObject* newObject1 = createEmptyObject("Test 1", smath::transform2D(smath::vec2(0, 0), 0, 0.0f, smath::vec2(2)));
    GameObject* newObject2 = createEmptyObject("Test 2", smath::transform2D(smath::vec2(2, 0), 0, 0.0f, smath::vec2(1.5f, 1.0f)));
    GameObject* newObject3 = createEmptyObject("Test 3", smath::transform2D(smath::vec2(0, 2), 0, 0.0f, smath::vec2(1.0f, 1.5f)));

    newObject2->setParent(newObject1);
    newObject3->setParent(newObject1);

    newObject1->getObjectData()->mMaterialKey = 0x1001u;

    newObject2->changeBehavior(new TestBehavior());

    // Setting active object index
    setActiveObject(newObject1);

    // Initializing Time
    Behavior::mTime.init();

    // Return true for successful initialization
    return true;
}
void GameObjectManager::cleanup()
{
    // Deleting all game objects
    removeAllObjects();
}


// Object Behaviour-Management Functions
void GameObjectManager::BehaviorUpdate()
{
    // Updating Behavior Time
    Behavior::mTime.UpdateTime();

    // Returning out if the root object is null
    if (!mpRootObject)
        return;

    // Setting a depth value and running the update recursviley
    int depth = 10;
    for (int i = 0; i < mpRootObject->getChildrenCount(); i++)
    {
        UpdateObjectBehavior(mpRootObject->getChildAtIndex(i), depth);
    }
}

// Private function for recursviely calling the update function of the behaviors
void GameObjectManager::UpdateObjectBehavior(GameObject* object, int& depth)
{
    // Returning out if the object or its behavior is null
    if (!object || !(object->getBehavior()))
        return;

    // Subtracting deoth
    depth--;

    // Checking if depth is invalid
    if (depth < 0)
        return;

    // Udpating the object
    object->getBehavior()->Update();

    // Updating the object's children
    for (int i = 0; i < object->getChildrenCount(); i++)
    {
        UpdateObjectBehavior(object->getChildAtIndex(i), depth);
    }
}


// Active Object Setters
void GameObjectManager::setActiveObject(GameObject* object)
{
    // Checking if new object is null
    if (object == nullptr)
        resetActiveObject();

    // Otherwise, set the active object
    mpActiveObject = object;
}
void GameObjectManager::resetActiveObject()
{
    // Setting the active object to be the root object
    mpActiveObject = mpRootObject;
}

// GameObject creation functions
GameObject* GameObjectManager::createEmptyObject(std::string name, smath::transform2D transform)
{
    // Creating a simple ahh game object
    GameObject* emptyObject = new GameObject(name, transform);

    // Adding the game object
    addGameObject(emptyObject);

    return emptyObject;
}
GameObject* GameObjectManager::createDefaultObject(std::string name, smath::transform2D transform)
{
    // Does nothing yet, need a material system
    return nullptr;
}

// GameObject vector functions
void GameObjectManager::addGameObject(GameObject* gameObject)
{
    // Ensuring the object isn't null
    if (!gameObject || !mpRootObject)
        return;

    // Pushing back the non-null object
    gameObject->setParent(mpRootObject);
}
void GameObjectManager::removeAllObjects()
{
    delete mpRootObject;
    mpRootObject = nullptr;
}