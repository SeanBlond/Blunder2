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

    // Functions for starting/running/pausing/ending the scene
    void StartScene();
    void UpdateScene();
    void PauseScene();
    void UnpauseScene();
    void ToggleScenePause();
    void EndScene();

    // Getters
    GameObject* getRootObject() { return &mRootObject; }
    GameObject* getActiveObject() { return mpActiveObject; }
    GameObject* getObjectAt(const int& index) { return (index < 0 || index > mpObjects.size()) ? nullptr : mpObjects[index].get(); }
    int getObjectCount() const { return (int)(mpObjects.size()); }
    bool getSceneRunning() const { return mSceneRunning; }
    bool getScenePaused() const { return mScenePaused; }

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

    bool mSceneRunning = false;
    bool mScenePaused = false;
};

#endif // !SCENE_MANAGER