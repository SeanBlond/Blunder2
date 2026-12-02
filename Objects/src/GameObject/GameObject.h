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

    // Getters
    int getChildrenCount() const { return (int)(mpChildren.size()); }
    GameObject* getChildAtIndex(const int& index);
    GameObject* getParent() { return mpParent; }
    ObjectUIData* getObjectUIData() { return &mUIData; }
    bool getDestroyed() const { return mDeletionMark; }

    // Behavior-Related Functions
    void changeBehavior(Behavior* newBehavior);
    ObjectData* getObjectData() { return &(mpObjectBehavior->mObjectData); }
    Behavior* getBehavior() { return mpObjectBehavior; }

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

    GameObject* mpParent = nullptr;
    std::vector<GameObject*> mpChildren; // feel free to deallocate these tho
    bool mDeletionMark = false;
};


#endif // !GAME_OBJECT
