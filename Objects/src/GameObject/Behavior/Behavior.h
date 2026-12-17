#ifndef BEHAVIOR
#pragma once

#include <smath/smath.h>
#include "../../Time/Time.h"
#include "../../Input/GameInput.h"
#include "../../Material/ObjectMaterial.h"
#include "../../Material/MaterialMap.h"

class GameObject;
class SceneManager;

// Struct for containing the game object data that will be referenced in a behaviour
struct ObjectData
{
    ObjectData(std::string objectName, smath::transform2D transform)
        : mTransform(transform), mName(objectName) {}

    smath::transform2D mTransform;
    std::string mName = "";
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
    virtual void onEnable() {}
    virtual void onDisable() {}

    // Pure Virtual Function for cloning a behavior
    virtual Behavior* clone() const = 0;

    // Object Data
    ObjectData mObjectData;
    ObjectMaterial mMaterial;

    // Static members
    static Time mTime;
    static GameInput mInput;
    static MaterialMap mMaterialMap;
    static smath::Camera mCamera;

    // GameObject Modifier Functions
    void Destroy();
    void SetActive(const bool& activity);

    // Behavior Type Getter
    int getBehaviorType() const { return mBehaviorType; }

protected:
    // SceneManager Functions
    GameObject* InstantiateObject(std::string name, smath::transform2D transform = smath::transform2D());
    GameObject* InstantiateParentedObject(std::string name, smath::transform2D transform = smath::transform2D());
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

    // Int that will track the type of the behavior (as managed by the game class)
    int mBehaviorType = -1;
    friend class Game;
};

#endif // !BEHAVIOR
