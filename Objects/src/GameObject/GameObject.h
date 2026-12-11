#ifndef GAME_OBJECT
#pragma once

#include <vector>
#include <memory>
#include <smath/smath.h>
#include "Behavior/Behavior.h"
#include "Behavior/BaseBehavior.h"

struct ObjectUIData
{
    bool mVisible = true;
    bool mSelectable = true;
    bool mDroppedDown = true;
};

class GameObject
{
public:
    // Constructor & Deconstructor
    GameObject(std::string name, smath::transform2D transform = smath::transform2D());
    ~GameObject();

    // Setters
    void setMaterial(Material* mat) { if (mpObjectBehavior) mpObjectBehavior->mMaterial.setMaterial(mat); }
    void setMaterial(ObjectMaterial objMat) { if (mpObjectBehavior) mpObjectBehavior->mMaterial = objMat; }
    void setActive(const bool& activity);

    // Getters
    int getChildrenCount() const { return (int)(mpChildren.size()); }
    GameObject* getChildAtIndex(const int& index);
    GameObject* getParent() { return mpParent; }
    bool getDestroyed() const { return mDeletionMark; }
    uint16_t getMaterialKey() { return (mpObjectBehavior ? mpObjectBehavior->mMaterial.getMaterialKey() : 0); }
    bool getObjectActive() const { return mObjectActive; }
    ObjectUIData getUIData() const { return mUIData; }
    Behavior* getBehavior() const { return mpObjectBehavior; }

    // Behavior-Related Functions
    void changeBehavior(Behavior* newBehavior);
    ObjectData* getObjectData() { return &(mpObjectBehavior->mObjectData); }

    // Object Runtime Functions
    void startObject();
    void updateObject();
    void endObject();

    // Hierarchy Functions
    void setParent(GameObject* parent);
    void addChild(GameObject* child);
    void removeParent();
    int findChild(GameObject* child);
    void removeChild(GameObject* child);
    void destroyObject();

private:
    // Object Behavior (which contains the object data)
    Behavior* mpObjectBehavior = nullptr;
    GameObject* mpParent = nullptr;
    std::vector<GameObject*> mpChildren; // feel free to deallocate these tho
    ObjectUIData mUIData;
    bool mObjectActive = true;
    bool mDeletionMark = false;
    bool mBehaviorStarted = false;

    // Making the windows a friend so it can access info on the object
    friend class ComponentWindow;
    friend class HierarchyWindow;
    friend class SceneManager;
};


#endif // !GAME_OBJECT
