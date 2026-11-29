#include "GameObject.h"

// Constructor & Deconstructor definition
GameObject::GameObject(std::string name, smath::transform2D transform)
{
    // Deleting the old behavior
    delete mpObjectBehavior;

    // Creating a new basic one from the data
    mpObjectBehavior = new Behavior(name, transform);
}
GameObject::~GameObject()
{
    // Deallocating all children
    deleteAllChildren();
}

// Getter definitions
GameObject* GameObject::getChildAtIndex(const int& index)
{
    // If index is invalid, return null
    if (index < 0 || index >= mpChildren.size())
        return nullptr;

    // Otherwise, return child
    return mpChildren[index];
}

// Behavior-Related Function definitions
void GameObject::changeBehavior(Behavior* newBehavior)
{
    // If the new behavior is null, create a new one from the old
    if (!newBehavior)
    {
        // Creating the basic behavior
        Behavior* newBehavior = new Behavior(mpObjectBehavior->mObjectData);

        // Deleting and assigning the new behavior
        delete mpObjectBehavior;
        mpObjectBehavior = newBehavior;
    }
    else
    {
        // Otherwise, update the new behavior object data
        newBehavior->mObjectData = mpObjectBehavior->mObjectData;

        // Deleting and assigning the new behavior
        delete mpObjectBehavior;
        mpObjectBehavior = newBehavior;
    }
}

void GameObject::setParent(GameObject* parent)
{
    if (this->mpParent != nullptr)
        removeParent();

    this->mpParent = parent;
    parent->addChild(this);

    if (parent)
        getObjectData()->mTransform.mpParent = &(parent->getObjectData()->mTransform);
}
void GameObject::addChild(GameObject* child)
{
    mpChildren.push_back(child);
}
void GameObject::removeParent()
{
    mpParent->removeChild(this);
    mpParent = nullptr;
}
void GameObject::removeChild(GameObject* child)
{
    int childIndex = findChild(child);

    if (childIndex == -1)
        return;
    else
    {
        mpChildren.erase(mpChildren.begin() + childIndex);
    }
}
int GameObject::findChild(GameObject* child)
{
    for (int i = 0; i < mpChildren.size(); i++)
    {
        if (mpChildren[i] == child)
            return i;
    }
    return -1;
}
void GameObject::deleteAllChildren()
{
    for (GameObject* object : mpChildren)
    {
        delete object;
        object = nullptr;
    }
    mpChildren.clear();
}