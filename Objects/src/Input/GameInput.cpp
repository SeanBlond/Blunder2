#include "GameInput.h"

// Data Management functions
bool GameInput::init()
{
    // Initializing the key vectors to be empty
    mKeysPreviousState = mKeysCurrentState = std::vector<uint8_t>(NUM_KEYS, 0);

    // Initializing the mouse state to be emtpy
    mMousePreviousState = mMouseCurrentState = std::vector<bool>(NUM_MOUSE_BUTTONS, 0);
    mMousePreviousPosition = mMouseCurrentPosition = smath::vec2(0);

    // Return true for succesful initialization
    return true;
}
void GameInput::cleanup()
{
    // Does nothing yet
}

// Key State Functions
bool GameInput::getKeyDown(const KeyCode& key)
{
    // Returning false if the key is invalid
    if ((int)key < 0 || (int)key > NUM_KEYS)
        return false;

    // Returning true if the current key state is 1 and the previous is 0
    return (mKeysCurrentState[key] && !(mKeysPreviousState[key]));
}
bool GameInput::getKeyHeld(const KeyCode& key)
{
    // Returning false if the key is invalid
    if ((int)key < 0 || (int)key > NUM_KEYS)
        return false;

    // Returning true if the current key state is 1
    return mKeysCurrentState[key];
}
bool GameInput::getKeyUp(const KeyCode& key)
{
    // Returning false if the key is invalid
    if ((int)key < 0 || (int)key > NUM_KEYS)
        return false;

    // Returning true if the current key state is 0
    return !(mKeysCurrentState[key]);
}
void GameInput::updateKeyState()
{
    // Storing the current keys into the previous keys
    mKeysPreviousState = mKeysCurrentState;

    // Getting the new keyboard state
    int numKeys = (int)NUM_KEYS;
    const bool* sdlKeyState = SDL_GetKeyboardState(&numKeys);

    // Copying the new key state into the current
    std::copy(sdlKeyState, sdlKeyState + NUM_KEYS, mKeysCurrentState.begin());
}

// Mouse State Functions
bool GameInput::getMouseButtonDown(const MouseCode& mouseButton)
{
    // Returning false if the mouse button is invalid
    if ((int)mouseButton < 0 || (int)mouseButton> NUM_MOUSE_BUTTONS)
        return false;

    // Returning true if the current key state is 1 and the previous is 0
    return (mMouseCurrentState[mouseButton] && !(mMousePreviousState[mouseButton]));
}
bool GameInput::getMouseButtonHeld(const MouseCode& mouseButton)
{
    // Returning false if the mouse button is invalid
    if ((int)mouseButton < 0 || (int)mouseButton> NUM_MOUSE_BUTTONS)
        return false;

    // Returning true if the current key state is 1
    return mMouseCurrentState[mouseButton];
}
bool GameInput::getMouseButtonUp(const MouseCode& mouseButton)
{
    // Returning false if the mouse button is invalid
    if ((int)mouseButton < 0 || (int)mouseButton> NUM_MOUSE_BUTTONS)
        return false;

    // Returning true if the current key state is 0
    return !(mMouseCurrentState[mouseButton]);
}
smath::vec2 GameInput::getMousePosition()
{
    // Returning current mouse pos
    return mMouseCurrentPosition;
}
smath::vec2 GameInput::getMouseDelta()
{
    // Returning current minus previous position
    return (mMouseCurrentPosition - mMousePreviousPosition);
}
void GameInput::updateMouseState()
{
    // Storing the current mouse info into the previous
    mMousePreviousState = mMouseCurrentState;
    mMousePreviousPosition = mMouseCurrentPosition;

    // Getting the new mouse state
    float newMouseX, newMouseY;
    SDL_MouseButtonFlags sdlMouseState = SDL_GetMouseState(&newMouseX, &newMouseY);

    // Updating the mouse position
    mMouseCurrentPosition = smath::vec2(newMouseX, newMouseY);

    // Updating the mouse keys
    mMouseCurrentState[0] = sdlMouseState & SDL_BUTTON_LMASK;
    mMouseCurrentState[1] = sdlMouseState & SDL_BUTTON_MMASK;
    mMouseCurrentState[2] = sdlMouseState & SDL_BUTTON_RMASK;
    mMouseCurrentState[3] = sdlMouseState & SDL_BUTTON_X1MASK;
    mMouseCurrentState[4] = sdlMouseState & SDL_BUTTON_X2MASK;
}