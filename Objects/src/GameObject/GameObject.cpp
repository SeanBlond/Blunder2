#include "GameObject.h"

// Constructor & Deconstructor definition
GameObject::GameObject(std::string name, smath::transform2D transform)
{
    // Creating a new basic one from the data
    mpObjectBehavior = new BaseBehavior(name, transform);

    // Setting the object of the behavior
    mpObjectBehavior->mpObject = this;
}
GameObject::~GameObject()
{
    // Deallocating the behavior
    delete mpObjectBehavior;
    mpObjectBehavior = nullptr;
}

// Setter definitions
void GameObject::setActive(const bool& activity)
{
    // If the new activity is the same as the old, do nothing
    if (activity == mObjectActive)
        return;

    // Otherwise, set the new value
    mObjectActive = activity;

    // If the new activity is true, call onEnable()
    if (mpObjectBehavior && activity)
        mpObjectBehavior->onEnable();

    // Otherwise, call onDisable()
    else if (mpObjectBehavior)
        mpObjectBehavior->onDisable();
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
    // If the new behavior is the same as the old, return out
    if (newBehavior == mpObjectBehavior)
        return;

    // If the new behavior is null, create a new one from the old
    if (!newBehavior)
    {
        // Creating the basic behavior
        Behavior* newBehavior = new BaseBehavior(mpObjectBehavior->mObjectData);
        newBehavior->mMaterial = mpObjectBehavior->mMaterial;

        // Deleting and assigning the new behavior
        delete mpObjectBehavior;
        mpObjectBehavior = newBehavior;
    }
    else
    {
        // Otherwise, update the new behavior object data
        newBehavior->mObjectData = mpObjectBehavior->mObjectData;
        newBehavior->mMaterial = mpObjectBehavior->mMaterial;

        // Deleting and assigning the new behavior
        delete mpObjectBehavior;
        mpObjectBehavior = newBehavior;
    }

    // Setting behavior started to be false
    mBehaviorStarted = false;

    // Setting the object of the new behavior
    mpObjectBehavior->mpObject = this;
}

// Object Runtime Function definitions
void GameObject::startObject()
{
    // Only starting behavior if the object is active and not already started
    if ((!mObjectActive || !mpObjectBehavior) || mBehaviorStarted)
        return;

    // Marking the behavior as started
    mBehaviorStarted = true;

    mpObjectBehavior->Start();
}
void GameObject::updateObject()
{
    // Only updating behavior if the object is active
    if (!mObjectActive || !mpObjectBehavior)
        return;

    // Calling start if the behvaior has not yet been started
    if (!mBehaviorStarted)
    {
        mBehaviorStarted = true;
        mpObjectBehavior->Start();
    }

    mpObjectBehavior->Update();
}
void GameObject::endObject()
{
    // Resetting behavior started boolean to false
    mBehaviorStarted = false;
}

// Hierarchy Function definitions
void GameObject::setParent(GameObject* parent)
{
    // Checking if the new parent is the same as the old
    if (mpParent == parent)
        return;

    // Removing parent if not null
    if (mpParent != nullptr)
        removeParent();

    // Setting new parent
    mpParent = parent;

    // Setting new parent info dependent on whether or not its null
    if (parent)
    {
        parent->addChild(this);
        getObjectData()->mTransform.mpParent = &(parent->getObjectData()->mTransform);
    }
    else
    {
        getObjectData()->mTransform.mpParent = nullptr;
    }

}
void GameObject::addChild(GameObject* child)
{
    mpChildren.push_back(child);
}
void GameObject::removeParent()
{
    // Returning if parent is already null
    if (!mpParent)
        return;

    mpParent->removeChild(this);
    mpParent = nullptr;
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
void GameObject::removeChild(GameObject* child)
{
    // Erasing the child
    std::erase(mpChildren, child);
}
void GameObject::destroyObject()
{
    // If already marked for deletion, return out
    if (mDeletionMark)
        return;

    // Otherwise, mark object for deletion
    mDeletionMark = true;

    // Loop through each child and destroy it
    for (GameObject* child : mpChildren)
    {
        child->destroyObject();
    }
}