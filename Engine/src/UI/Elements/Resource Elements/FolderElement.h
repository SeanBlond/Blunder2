#ifndef FOLDER_RESOURCE_ELEMENT
#pragma once

#include "ResourceElement.h"

class FolderUIResource : public UIResource
{
public:
    // Folder Type Enum
    enum FolderType { UI_FOLDER_RETURN, UI_FOLDER_SHADER, UI_FOLDER_MATERIAL };

    // Constructor
    FolderUIResource(UIQuad quad, FolderType type)
        : mFolderType(type), UIResource(quad, (type == UI_FOLDER_RETURN ? "Return" : (type == UI_FOLDER_SHADER ? "Shaders" : "Materials")), UI_FOLDER) {}

    // Override Functions (UIResource)
    void deleteResource() override {} // Does Nothing
    void updateName() override {} // Does Nothing
    void clickAction() override
    {
        // Broadcasting an int event that contains the folder type
        EventSystem::getInstance()->fire(IntValueEvent(EVENT_SOFTWARE_FOLDER_OPEN, (int)mFolderType));
    }
    void drawElementSymbol(GraphicsRenderer* renderer, const UIQuad& symbolQuad, const float& layerOffset) override
    {
        // Drawing an image of a folder
        renderer->addTexQuad(symbolQuad.getSDL_FRect(), layerOffset + 0.01f, (mFolderType == UI_FOLDER_RETURN ? "Folder_Return_Symbol" : "Folder_Symbol"));
    }

private:
    FolderType mFolderType;
};

#endif // !FOLDER_RESOURCE_ELEMENT
