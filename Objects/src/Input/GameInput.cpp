#include "GameInput.h"

// Data Management functions
bool GameInput::init()
{
    // Initializing the two vectors to be empty
    mKeysPreviousState = mKeysCurrentState = std::vector<uint8_t>(NUM_KEYS, 0);

    // Return true for succesful initialization
    return true;
}
void GameInput::cleanup()
{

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