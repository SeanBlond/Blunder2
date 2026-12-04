#ifndef COMPONENT_WINDOW
#pragma once

#include <Objects/Objects.h>
#include "../UIWindows.h"

struct ComponentUIGroup
{
    ComponentUIGroup(std::string name, bool droppedDown = true)
        : mName(name), mDroppedDown(droppedDown) {}
    ~ComponentUIGroup()
    {
        // Deleting each element
        for (UIElement* element : mpElements)
        {
            delete element; 
            element = nullptr;
        }
        mpElements.clear();
    }

    std::string mName;
    std::vector<UIElement*> mpElements;
    UIQuad mQuad = UIQuad();
    bool mDroppedDown;
};

class ComponentWindow : public UIWindow, public EventListener
{
public:
    // Constructor(s)
    ComponentWindow(ActiveObject* gameObject, float width, float height, float xoffset, float yoffset)
        : mpActiveObject(gameObject), UIWindow(width, height, xoffset, yoffset, "Components") {}
    ComponentWindow(ActiveObject* gameObject)
        : mpActiveObject(gameObject), UIWindow(0, 0, 0, 0, "Components") {}
    ~ComponentWindow() { removeAllComponentGroups(); }

    // Component & Element related functions (some overrides)
    void removeAllComponentGroups();
    void addComponentGroup(ComponentUIGroup* componentGroup);
    void generateComponentGroups();
    void updateActiveObject(ActiveObject* newObject);
    void updateComponentGroupPositions();
    UIElement* getElementAtPos(smath::ivec2 position) override;

    // Override functions (UIWindow)
    void OpenWindow() override;
    void CloseWindow() override;
    void ResizeWindow() override;
    void DrawWindow(GraphicsRenderer* renderer) override;

    // Override functions (EventListener)
    void handleEvent(const Event& event) override;

private:
    ActiveObject* mpActiveObject = nullptr; // DOES NOT OWN, DO NOT DEALLOCATE
    std::vector<ComponentUIGroup*> mpComponentGroups;

    // Component Generation functions
    ComponentUIGroup* generateBasicGroup(GameObject* gameObject, float uiScale, float& yPos);
    ComponentUIGroup* generateTransformGroup(GameObject* gameObject, float uiScale, float& yPos);
    ComponentUIGroup* generateMaterialGroup(GameObject* gameObject, float uiScale, float& yPos);
};

#endif // !COMPONENT_WINDOW
