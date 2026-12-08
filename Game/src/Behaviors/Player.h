#pragma once
#include <Objects/Objects.h>
#include <smath/smath.h>
#include <vector>

#include "Rock.h"

class PlayerBehavior : public Behavior
{
public:
    PlayerBehavior() : Behavior() {}

    void Update() override
    {
        // Walking & Throwing direction
        if (mInput.getKeyHeld(KEY_A)) // GOING LEFT
        {
            mObjectData.mTransform.mPosition.x -= WALK_SPEED * mTime.deltaTime();
            mThrowingDirection = -0.75f * WALK_SPEED;
        }
        else if (mInput.getKeyHeld(KEY_D)) // GOING RIGHT
        {
            mObjectData.mTransform.mPosition.x += WALK_SPEED * mTime.deltaTime();
            mThrowingDirection = 0.75f * WALK_SPEED;
        }
        else
        {
            mThrowingDirection = 0.0f;
        }

        // Rock Throwing
        if (mInput.getKeyDown(KEY_SPACE) && mRocksLeft > 0)
        {
            // Instantiating a new object at a point
            GameObject* rock = InstantiateObject("ROCK", mObjectData.mTransform.mPosition - smath::vec2(0, 1), smath::vec2(0.5f));
            rock->setMaterial(mMaterialMap.getMaterial("Rock"));

            // Defining the behavior
            RockBehavior* behavior = new RockBehavior();
            behavior->setXVelocity(mThrowingDirection);
            rock->changeBehavior(behavior);

            // Decreasing number of rocks
            mRocksLeft--;
        }
    }


    Behavior* clone() const override
    {
        return new PlayerBehavior(*this);
    }

private:
    const float WALK_SPEED = 8.0f;
    const int MAX_ROCKS = 10;
    float mThrowingDirection = 0.0f;
    int mRocksLeft = MAX_ROCKS;

};