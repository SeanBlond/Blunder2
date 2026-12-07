#ifndef TEXT_ENTRY
#pragma once

#include "../UIElement.h"

class TextEntry : public UIElement, public TextInput
{
public:
    TextEntry(UIQuad quad, std::string* value, Event* enterEvent = nullptr)
        : mpValue(value), mpEnterEvent(enterEvent), UIElement(quad, UI_TEXT_ENTRY), TextInput(*value) {
        setValue(*mpValue); generateInteractable();
    }
    ~TextEntry()
    {
        delete mpEnterEvent;
        mpEnterEvent = nullptr;
    }

    // Element Functions
    void setValue(const std::string& value) { (*mpValue) = value; }
    void setValue(std::string* value) { this->mpValue = value; }

    // Override functions
    void generateInteractable() override;
    void onRelease(MouseClickData clickData) override;
    void drawElement(GraphicsRenderer* renderer, float layerOffset) override;
    TextInput* getTextInput() override { return this; }
    void handleInput() override;

private:
    std::string* mpValue = nullptr; // DOES NOT OWN, DO NOT DEALLOCATE
    Event* mpEnterEvent = nullptr;
};

#endif // !TEXT_ENTRY
