#ifndef GAME_INPUT
#pragma once

#include <vector>
#include <SDL3/SDL.h>
#include <smath/smath.h>

// Enum for key input classification
enum KeyCode
{
    KEY_A = SDL_SCANCODE_A,
    KEY_B = SDL_SCANCODE_B,
    KEY_C = SDL_SCANCODE_C,
    KEY_D = SDL_SCANCODE_D,
    KEY_E = SDL_SCANCODE_E,
    KEY_F = SDL_SCANCODE_F,
    KEY_G = SDL_SCANCODE_G,
    KEY_H = SDL_SCANCODE_H,
    KEY_I = SDL_SCANCODE_I,
    KEY_J = SDL_SCANCODE_J,
    KEY_K = SDL_SCANCODE_K,
    KEY_L = SDL_SCANCODE_L,
    KEY_M = SDL_SCANCODE_M,
    KEY_N = SDL_SCANCODE_N,
    KEY_O = SDL_SCANCODE_O,
    KEY_P = SDL_SCANCODE_P,
    KEY_Q = SDL_SCANCODE_Q,
    KEY_R = SDL_SCANCODE_R,
    KEY_S = SDL_SCANCODE_S,
    KEY_T = SDL_SCANCODE_T,
    KEY_U = SDL_SCANCODE_U,
    KEY_V = SDL_SCANCODE_V,
    KEY_W = SDL_SCANCODE_W,
    KEY_X = SDL_SCANCODE_X,
    KEY_Y = SDL_SCANCODE_Y,
    KEY_Z = SDL_SCANCODE_Z,

    KEY_1 = SDL_SCANCODE_1,
    KEY_2 = SDL_SCANCODE_2,
    KEY_3 = SDL_SCANCODE_3,
    KEY_4 = SDL_SCANCODE_4,
    KEY_5 = SDL_SCANCODE_5,
    KEY_6 = SDL_SCANCODE_6,
    KEY_7 = SDL_SCANCODE_7,
    KEY_8 = SDL_SCANCODE_8,
    KEY_9 = SDL_SCANCODE_9,
    KEY_0 = SDL_SCANCODE_0,

    KEY_RETURN = SDL_SCANCODE_RETURN,
    KEY_ESCAPE = SDL_SCANCODE_ESCAPE,
    KEY_BACKSPACE = SDL_SCANCODE_BACKSPACE,
    KEY_TAB = SDL_SCANCODE_TAB,
    KEY_SPACE = SDL_SCANCODE_SPACE,
};

// Enum for mouse input classifaction
enum MouseCode
{
    MOUSE_BUTTON_LEFT,
    MOUSE_BUTTON_MIDDLE,
    MOUSE_BUTTON_RIGHT,
    MOUSE_BUTTON_1,
    MOUSE_BUTTON_2,
};


class GameInput
{
public:
    GameInput() {}
    ~GameInput() { cleanup(); }
    
    // Data Management functions
    bool init();
    void cleanup();

    // Key State Functions
    bool getKeyDown(const KeyCode& key);
    bool getKeyHeld(const KeyCode& key);
    bool getKeyUp(const KeyCode& key);
    void updateKeyState();

    // Mouse State Functions
    bool getMouseButtonDown(const MouseCode& mouseButton);
    bool getMouseButtonHeld(const MouseCode& mouseButton);
    bool getMouseButtonUp(const MouseCode& mouseButton);
    smath::vec2 getMousePosition();
    smath::vec2 getMouseDelta();
    void updateMouseState();

private:
    // Members for tracking the key states
    std::vector<uint8_t> mKeysPreviousState;
    std::vector<uint8_t> mKeysCurrentState;
    const uint8_t NUM_KEYS = 45;

    // Members for tracking mouse state
    std::vector<bool> mMousePreviousState;
    std::vector<bool> mMouseCurrentState;
    const uint8_t NUM_MOUSE_BUTTONS = 5;
    smath::vec2 mMousePreviousPosition;
    smath::vec2 mMouseCurrentPosition;
};

#endif // !GAME_INPUT
