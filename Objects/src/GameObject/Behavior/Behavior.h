#ifndef BEHAVIOR
#pragma once

#include <smath/smath.h>
#include "../../Time/Time.h"
#include "../../Input/GameInput.h"

class GameObject;
class SceneManager;

// Struct for containing the game object data that will be referenced in a behaviour
struct ObjectData
{
    ObjectData(std::string objectName, smath::transform2D transform, uint16_t materialKey = 0, bool objectActive = true)
        : mTransform(transform), mName(objectName), mMaterialKey(materialKey), mActive(objectActive) {}

    smath::transform2D mTransform;
    std::string mName = "";
    uint16_t mMaterialKey = 0;
    bool mActive = true;
};

class Behavior
{
public:
    Behavior() : mObjectData("", smath::transform2D()) {}
    Behavior(ObjectData objectData) : mObjectData(objectData) {}
    Behavior(std::string name, smath::transform2D transform) : mObjectData(name, transform) {}

    // Virtual Functions
    virtual void Start() {}
    virtual void Update() {}

    // Object Data
    ObjectData mObjectData;    

    // Static members
    static Time mTime;
    static GameInput mInput;

protected:
    // GameObject Modifier Functions
    void Destroy();

    // SceneManager Functions
    GameObject* InstantiateObject(std::string name, smath::transform2D position = smath::transform2D());
    GameObject* InstantiateParentedObject(std::string name, smath::transform2D position = smath::transform2D());
    GameObject* InstantiateObject(std::string name, smath::vec2 position, smath::vec2 scale = smath::vec2(1), float rotation = 0.0f, uint8_t layer = 0);
    GameObject* InstantiateParentedObject(std::string name, smath::vec2 position, smath::vec2 scale = smath::vec2(1), float rotation = 0.0f, uint8_t layer = 0);
    GameObject* FindObjectByName(std::string name);


private:
    // Private game object reference so custom behaviors cannot delete it
    GameObject* mpObject = nullptr; // DOES NOT OWN, DO NOT DEALLOCATE
    friend class GameObject;

    // Private static reference to the scene manager
    static SceneManager* mpSceneManager; // DOES NOT OWN, DO NOT DEALLOCATE
    friend class SceneManager;

};

#endif // !BEHAVIOR
