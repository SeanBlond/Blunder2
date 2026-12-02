#ifndef SCENE_MANAGER
#pragma once

#include <vector>
#include <memory>
#include "../GameObject/GameObject.h"

class SceneManager
{
public:
    // Cosntructor & Deconstructor
    SceneManager() {}
    ~SceneManager() { cleanup(); }

    // Data Management functions
    bool init();
    void cleanup();

    // Behavior Management Functions
    void StartBehaviors();
    void UpdateBehaviors();

    // Getters
    GameObject* getRootObject() { return &mRootObject; }
    GameObject* getActiveObject() { return mpActiveObject; }
    GameObject* getObjectAt(const int& index) { return (index < 0 || index > mpObjects.size()) ? nullptr : mpObjects[index].get(); }
    int getObjectCount() const { return (int)(mpObjects.size()); }

    // Setters
    void setActiveObject(GameObject* object) { mpActiveObject = object; }

    // GameObject Creation/Removal
    GameObject* createGameObject(std::string name, smath::transform2D transform = smath::transform2D());
    void removeAllObjects();
    void cleanupDestroyedObjects();

private:
    GameObject mRootObject = GameObject("ROOT");
    GameObject* mpActiveObject = nullptr;
    std::vector<std::unique_ptr<GameObject>> mpObjects;
};

#endif // !SCENE_MANAGER