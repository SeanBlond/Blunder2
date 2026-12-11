#pragma once
#include "../../UIElement.h"
#include <Game/Game.h>

class BehaviorDropdown : public UIElement
{
public:
    BehaviorDropdown(UIQuad quad, GameObject* object)
        : mpObject(object), UIElement(quad, UI_DROPDOWN)
    {
        generateInteractable();
        storeBehaviorName();
    }
    ~BehaviorDropdown() {}

    // Override functions
    void generateInteractable() override;
    void onClick(MouseClickData clickData) override;
    void onHold(MouseClickData clickData) override;
    void onRelease(MouseClickData clickData) override;
    void drawElement(GraphicsRenderer* renderer, float layerOffset) override;

    // Function for defining and storing the game object's material's name
    void storeBehaviorName();

private:

    GameObject* mpObject = nullptr; // DOES NOT OWN, DO NOT DEALLOCATE
    std::string mStoredBehaviorName = "";

    // Interaction Elements
    UIQuad mInteractableQuad;
    std::vector<Game::BehaviorType> mBehaviorOptions;
    int mIndex = 0;
    bool mDroppedDown = false;
};