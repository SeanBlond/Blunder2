#ifndef INPUT
#pragma once

#include <iostream>
#include <SDL3/SDL.h>
#include "../Events/EventSystem.h"
#include "../graphics/GraphicsDevice.h"

// Class that manages various input using the Event System
class InputSystem
{
public:
    // Constructor & Deconstructor
    InputSystem() {}
    ~InputSystem() { cleanup(); }

    // Managment Functions
    bool init();
    void cleanup();
    void updateInput();

    // Functions for handling SDL Events (converting them to related softwate events)
    void handleSDLKeyEvent(SDL_Event event);
    void handleSDLMouseInputEvent(SDL_Event event);
    void handleSDLMouseMotionEvent(SDL_Event event);
    void handleSDLDropEvent(SDL_Event event);
    void handleSDLTextInputEvent(SDL_Event event);

private:
    SDL_Event mEvent;
};

#endif // !INPUT
