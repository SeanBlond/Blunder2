#ifndef BUILD_GRAPHICS_DEVICE
#pragma once

#include <iostream>
#include <mutex>
#include <SDL3/SDL.h>
#include <SDL3/SDL_gpu.h>
#include <smath/smath.h>
#include "BuildGraphicsBuffer.h"

// Singleton Class that manages all stuff SDL_GPUDevice related
class BuildGraphicsDevice
{
public:
    // Functions related to the instance of the singleton
    static BuildGraphicsDevice* createInstance();
    static BuildGraphicsDevice* getInstance();
    static void destroyInstance();

    // Initializing and Clean-up functions
    bool init(unsigned int width, unsigned int height, std::string windowName);
    void cleanup();

    // Getters
    SDL_GPUDevice* getDevice() { return mpDevice; }
    float getDisplayWidth() const { return mDisplayDimensions.x; }
    float getDisplayHeight() const { return mDisplayDimensions.y; }
    smath::vec2 getDisplayDimensions() const { return mDisplayDimensions; }
    SDL_FRect getDisplayRect() const { return { 0, 0, mDisplayDimensions.x, mDisplayDimensions.y }; }
    SDL_Window* getWindow() const { return mpWindow; }
    smath::mat4 getProjectionMatrix() const;
    BuildGraphicsBuffer* getBuildBuffer() { return mpBuildBuffer; }

    // Setters
    void setDisplayDimensions(const unsigned int& width, const unsigned int& height) { mDisplayDimensions = smath::vec2((float)width, (float)height); updateBufferSizing(); }
    void setDisplayDimensions(const float& width, const float& height) { mDisplayDimensions = smath::vec2(width, height); updateBufferSizing(); }
    void setDisplayDimensions(const smath::vec2& dimensions) { mDisplayDimensions = dimensions; updateBufferSizing(); }

    // Buffer Functions
    void updateBufferSizing();
    void drawBuffer();

    // Disallowing the copy constructor and assignment operator
    BuildGraphicsDevice(BuildGraphicsDevice& instance) = delete;
    void operator=(const BuildGraphicsDevice& instance) = delete;

private:
    // Instance and thread-safety member variables
    static BuildGraphicsDevice* mpInstance;
    static std::mutex mThread;
    static bool mInitialized;

    // Member Variables
    SDL_GPUDevice* mpDevice = nullptr;
    SDL_Window* mpWindow = nullptr;
    smath::vec2 mDisplayDimensions;

    // Game Object Buffer
    BuildGraphicsBuffer* mpBuildBuffer = nullptr;

    // Making the constructor & deconstructor private to enfore the singleton
    BuildGraphicsDevice() {}
    ~BuildGraphicsDevice() { cleanup(); }
};


#endif // !BUILD_GRAPHICS_DEVICE
