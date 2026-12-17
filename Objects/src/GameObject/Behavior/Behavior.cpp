#include "Behavior.h"
#include "../GameObject.h"
#include "../../Scene/SceneManager.h"

// Defining the static members
Time Behavior::mTime;
GameInput Behavior::mInput;
MaterialMap Behavior::mMaterialMap;
smath::Camera Behavior::mCamera;
SceneManager* Behavior::mpSceneManager = nullptr;

// GameObject Modifier Function definitions
void Behavior::Destroy()
{
    // Returning out if object is null
    if (!mpObject)
        return;

    // Calling the destroy function of the gameobject
    mpObject->destroyObject();
}
void Behavior::SetActive(const bool& activity)
{
    // Returning out if object is null
    if (!mpObject) 
        return; 
    
    // Calling the objects set active function
    mpObject->setActive(activity);
}

// SceneManager Function definitions
GameObject* Behavior::InstantiateObject(std::string name, smath::transform2D transform)
{
    // Returning out if the scene manager is null
    if (!mpSceneManager)
        return nullptr;

    // Otherwise, create a object from the info provided
    GameObject* newObject = mpSceneManager->createRuntimeGameObject(name, transform);

    // Returning the new object
    return newObject;
}
GameObject* Behavior::InstantiateParentedObject(std::string name, smath::transform2D transform)
{
    // Returning out if the scene manager is null
    if (!mpSceneManager)
        return nullptr;

    // Otherwise, create a object from the info provided
    GameObject* newObject = mpSceneManager->createRuntimeGameObject(name, transform);

    // Setting the new object's parent
    newObject->setParent(mpObject);

    // Returning the new object
    return newObject;
}
GameObject* Behavior::InstantiateObject(std::string name, smath::vec2 position, smath::vec2 scale, float rotation, uint8_t layer)
{
    return InstantiateObject(name, smath::transform2D(position, layer, rotation, scale));
}
GameObject* Behavior::InstantiateParentedObject(std::string name, smath::vec2 position, smath::vec2 scale, float rotation, uint8_t layer)
{
    return InstantiateParentedObject(name, smath::transform2D(position, layer, rotation, scale));
}
GameObject* Behavior::FindObjectByName(std::string name)
{
    // Returning null if the scene manager doesn't exist
    if (!mpSceneManager)
        return nullptr;

    // Looping through each object in the scene
    for (int i = 0; i < mpSceneManager->getRuntimeObjectCount(); i++)
    {
        if (mpSceneManager->getRuntimeObjectAt(i)->getObjectData()->mName == name)
        {
            // Object found! return out
            return mpSceneManager->getRuntimeObjectAt(i);
        }
    }

    // Returning null for no object found
    return nullptr;
}