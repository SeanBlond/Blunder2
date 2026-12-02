#ifndef GAME_OBJECT
#pragma once

#include <vector>
#include <memory>
#include <smath/smath.h>
#include "Behavior/Behavior.h"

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
    void setMaterialKey(const uint16_t& key) { mMaterialKey = key; }
    void setActive(const bool& activity);

    // Getters
    int getChildrenCount() const { return (int)(mpChildren.size()); }
    GameObject* getChildAtIndex(const int& index);
    GameObject* getParent() { return mpParent; }
    bool getDestroyed() const { return mDeletionMark; }
    uint16_t getMaterialKey() const { return mMaterialKey; }
    bool getObjectActive() const { return mObjectActive; }
    ObjectUIData getUIData() const { return mUIData; }

    // Behavior-Related Functions
    void changeBehavior(Behavior* newBehavior);
    ObjectData* getObjectData() { return &(mpObjectBehavior->mObjectData); }

    // Object Runtime Functions
    void startObject();
    void updateObject();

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
    ObjectUIData mUIData;
    uint16_t mMaterialKey = 0;
    bool mObjectActive = true;

    GameObject* mpParent = nullptr;
    std::vector<GameObject*> mpChildren; // feel free to deallocate these tho
    bool mDeletionMark = false;

    // Making the windows a friend so it can access info on the object
    friend class ComponentWindow;
    friend class HierarchyWindow;
};


#endif // !GAME_OBJECT
