#pragma once
#include <Objects/Objects.h>
#include <smath/smath.h>

class RockBehavior : public Behavior
{
public:
    RockBehavior() : Behavior() {}

    void Start() override
    {

    }

    void Update() override
    {

    }


    Behavior* clone() const override
    {
        return new RockBehavior(*this);
    }

private:
};