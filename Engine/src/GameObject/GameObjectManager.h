#ifndef GAMEOBJECT_MANHGER
#pragma once

#include <vector>
#include <smath/smath.h>
#include <Objects/Objects.h>
#include <Game/Game.h>

class GameObjectManager
{
public:
    // Constructor & Deocnstructor
    GameObjectManager() {}
    ~GameObjectManager() { cleanup(); }

    // Data management functions
    bool init();
    void cleanup();

    // Object Behaviour-Management Functions
    void BehaviorUpdate();

    // Getters
    GameObject* getActiveObject() { return mpActiveObject; }
    GameObject* getRootObject() { return mpRootObject; }

    // Active Object Setters
    void setActiveObject(GameObject* object);
    void resetActiveObject();

    // GameObject creation functions
    GameObject* createEmptyObject(std::string name, smath::transform2D transform = smath::transform2D());
    GameObject* createDefaultObject(std::string name, smath::transform2D transform = smath::transform2D());

    // GameObject vector functions
    void addGameObject(GameObject* gameObject);
    void removeAllObjects();

private:
    GameObject* mpRootObject = nullptr;
    GameObject* mpActiveObject = nullptr;

    // Private function for recursviely calling the update function of the behaviors
    void UpdateObjectBehavior(GameObject* object, int& depth);
};

#endif // !GAMEOBJECT_MANHGER
