#ifndef HIERARCHY_WINDOW
#pragma once

#include <Objects/Objects.h>
#include "../UIWindows.h"

struct HierarchyUIGroup
{
    HierarchyUIGroup(GameObject* object) : mpObject(object) {}
    ~HierarchyUIGroup()
    {
        // Deleting each element
        for (UIElement* element : mpElements)
        {
            delete element;
            element = nullptr;
        }
        mpElements.clear();
    }

    bool getDroppedDown() { return (mpObject ? mpObject->getUIData().mDroppedDown : false); }

    GameObject* mpObject = nullptr; // DOES NOT OWN, DO NOT DEALLOCATE
    std::vector<UIElement*> mpElements;
    UIQuad mQuad = UIQuad();
};

class HierarchyWindow : public UIWindow, public EventListener
{
public:
    // Constructor(s)
    HierarchyWindow(SceneManager* sceneManager, float width, float height, float xoffset, float yoffset)
        : mpSceneManager(sceneManager), UIWindow(width, height, xoffset, yoffset, "Hierarchy") {}
    HierarchyWindow(SceneManager* sceneManager)
        : mpSceneManager(sceneManager), UIWindow(0, 0, 0, 0, "Hierarchy") {}
    ~HierarchyWindow() { removeAllHierarchyGroups(); }

    // Object Related Functions
    void setSceneManager(SceneManager* sceneManager) { this->mpSceneManager = sceneManager; updateRootObject(); }
    void updateRootObject();
    GameObject* getActiveObject();

    // HierarchyGroup & Element related functions (some overrides)
    void removeAllHierarchyGroups();
    void addGroupFromObject(GameObject* object, float uiScale, float& yPos, int indent);
    void generateHierarchyGroups();
    void updateHierarchyGroupPositions();
    UIElement* getElementAtPos(smath::ivec2 position) override;

    // Override functions (UIWindow)
    void OpenWindow() override;
    void CloseWindow() override;
    void ResizeWindow() override;
    void DrawWindow(GraphicsRenderer* renderer) override;

    // Override functions (EventListener)
    void handleEvent(const Event& event) override;

private:
    SceneManager* mpSceneManager = nullptr; // DOES NOT OWN, DO NOT DEALLOCATE
    GameObject* mpRootObject = nullptr; // DOES NOT OWN, DO NOT DEALLOCATE
    std::vector<HierarchyUIGroup*> mpHierarchyGroups;
    const float INDENT_SCALE = 20.0f;
};

#endif // !HIERARCHY_WINDOW
