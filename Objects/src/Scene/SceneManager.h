#ifndef SCENE_MANAGER
#pragma once

#include <vector>
#include <memory>
#include "../GameObject/GameObject.h"

class ActiveObject
{
public:
    ActiveObject(GameObject* object = nullptr) : mpObject(object) {}

    // Getters
    GameObject* getObject() { return mpObject; }
    bool getDeallocated() { return (mpObject == nullptr); }

    // Setters/Modifiers
    void setObject(GameObject* object) { mpObject = object; }
    void deleteObject() { setObject(nullptr); }

private:
    GameObject* mpObject = nullptr;
};

class SceneManager
{
public:
    // Cosntructor & Deconstructor
    SceneManager() {}
    ~SceneManager() { cleanup(); }

    // Data Management functions
    bool init();
    void cleanup();

    // Functions for starting/running/pausing/ending the scene
    void StartScene();
    void UpdateScene();
    void PauseScene();
    void UnpauseScene();
    void ToggleScenePause();
    void EndScene();
    void UpdateScreenSize(const smath::vec2& size);

    // Getters (Base Objects)
    GameObject* getRootObject() { return &mRootObject; }
    ActiveObject* getActiveObject() { return &mpActiveObject; }
    GameObject* getObjectAt(const int& index) { return (index < 0 || index > mpObjects.size()) ? nullptr : mpObjects[index].get(); }
    int getObjectCount() const { return (int)(mpObjects.size()); }

    // Getters (Runtime Objects)
    GameObject* getRuntimeRootObject() { return &mRuntimeRootObject; }
    ActiveObject* getRuntimeActiveObject() { return &mpRuntimeActiveObject; }
    GameObject* getRuntimeObjectAt(const int& index) { return (index < 0 || index > mpRuntimeObjects.size()) ? nullptr : mpRuntimeObjects[index].get(); }
    int getRuntimeObjectCount() const { return (int)(mpRuntimeObjects.size()); }
    bool getRuntimeObjectsChanged();

    // Misc. Getters
    GameObject* getCurrentRootObject() { return (mSceneRunning ? &mRuntimeRootObject : &mRootObject); }
    ActiveObject* getCurrentActiveObject() { return (mSceneRunning ? &mpRuntimeActiveObject : &mpActiveObject); }
    bool getSceneRunning() const { return mSceneRunning; }
    bool getScenePaused() const { return mScenePaused; }

    // Setters
    void setActiveObject(GameObject* object) { mpActiveObject.setObject(object); }
    void setRuntimeActiveObject(GameObject* object) { mpRuntimeActiveObject.setObject(object); }

    // GameObject Creation/Removal
    GameObject* createGameObject(std::string name, smath::transform2D transform = smath::transform2D());
    void removeObject(GameObject* deleteObject);
    void removeAllObjects();
    void cleanupDestroyedObjects();
    GameObject* createRuntimeGameObject(std::string name, smath::transform2D transform = smath::transform2D());

    // Collision Detection (very very simple)
    //std::vector<GameObject*> checkForCollision(GameObject* origin);
    //std::vector<GameObject*> checkForCollisionWithName(GameObject* origin, const std::string& targetName);

private:
    GameObject mRootObject = GameObject("ROOT");
    ActiveObject mpActiveObject;
    std::vector<std::unique_ptr<GameObject>> mpObjects;

    // Runtime Object stuff
    GameObject mRuntimeRootObject = GameObject("RUNTIME_ROOT");
    ActiveObject mpRuntimeActiveObject;
    std::vector<std::unique_ptr<GameObject>> mpRuntimeObjects;
    bool mRuntimeObjectsChanged = false;

    GameObject* convertToRuntimeObject(const GameObject* refObject);
    void generateRuntimeObjects();
    void clearRuntimeObjects();

    bool mSceneRunning = false;
    bool mScenePaused = false;

    smath::vec2 mScreenSize = smath::vec2();
};

#endif // !SCENE_MANAGER