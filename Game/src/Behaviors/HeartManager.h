#pragma once
#include <Objects/Objects.h>
#include <smath/smath.h>

class HeartManagerBehavior : public Behavior
{
public:
    HeartManagerBehavior() : Behavior() {}

    // Heart Management Functions
    void spawnHearts(const int& numHearts)
    {
        // Creating the (alive) heart objects
        for (int i = 0; i < numHearts; i++)
        {
            // Creating the heart object
            std::string name = "Heart " + std::to_string(i);
            GameObject* heart = InstantiateParentedObject(name, smath::vec2(2.5f * i, 0.0f), smath::vec2(2), 0.0f, 200);

            // Assigning the material
            heart->setMaterial(mMaterialMap.getMaterial("Heart"));

            // Adding the object
            mpHearts.push_back(heart);
        }
    }
    void setHearts(const int& aliveHearts)
    {
        // Starting from the alive hearts and looping to the end, set the hearts to be dead
        for (int i = aliveHearts; i < mpHearts.size(); i++)
        {
            mpHearts[i]->setMaterial(mMaterialMap.getMaterial("DeadHeart"));
        }
    }

    void Update() override
    {
        // Moving the transform to match the camera
        mObjectData.mTransform = mCamera.getTopLeft() + smath::vec2(1.5f);
    }

    Behavior* clone() const override
    {
        return new HeartManagerBehavior(*this);
    }

private:
    std::vector<GameObject*> mpHearts; // DO NOT DEALLOCATE POINTERS
};