#include "BuildGraphicsDevice.h"

// * ------------------------------------------------ *
// |  BuildGraphicsDevice Class Function Definitions  |
// * ------------------------------------------------ *

// Before those little function definitions, the static member variables must be initialized
BuildGraphicsDevice* BuildGraphicsDevice::mpInstance = nullptr;
bool BuildGraphicsDevice::mInitialized = false;
std::mutex BuildGraphicsDevice::mThread;

// Functions related to the instance of the singleton
BuildGraphicsDevice* BuildGraphicsDevice::createInstance()
{
    // If the instance already exists, destroy it so it can be recreated
    if (mpInstance)
        destroyInstance();

    // Locking the thread 
    std::lock_guard<std::mutex> lock(mThread);

    // Creating the instance
    mpInstance = new BuildGraphicsDevice();

    // Returning the instance
    return mpInstance;
}
BuildGraphicsDevice* BuildGraphicsDevice::getInstance()
{
    // Creating the instance if it's not already
    if (!mpInstance)
        createInstance();

    // Returning the instance
    return mpInstance;
}
void BuildGraphicsDevice::destroyInstance()
{
    // Deleting the instance and setting it to null
    delete mpInstance;
    mpInstance = nullptr;
}

// Getter Definitions
smath::mat4 BuildGraphicsDevice::getProjectionMatrix() const
{
    float wS = 2.0f / mDisplayDimensions.x;
    float hS = 2.0f / mDisplayDimensions.y;
    smath::mat4 outputMatrix = smath::mat4({
        wS,   0.0f, 0.0f, -1.0f,
        0.0f, -hS,  0.0f,  1.0f,
        0.0f, 0.0f, 1.0f,  0.0f,
        0.0f, 0.0f, 0.0f,  1.0f
        });
    return outputMatrix;
}

// Initializing and Clean-up functions
bool BuildGraphicsDevice::init(unsigned int width, unsigned int height, std::string windowName)
{
    // Returning false if already initialized
    if (mInitialized)
        return false;

    //Initialize SDL Video
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cout << "Could not initialize SDL3: " << SDL_GetError();
        return false;
    }

    // Creating the window
    mpWindow = SDL_CreateWindow(windowName.c_str(), width, height, SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL);

    // Return false if the window is not initialized properly
    if (!mpWindow)
    {
        std::cout << "Failed to create Window with errors: " << SDL_GetError() << std::endl;
        return false;
    }

    // Creating the GPU Device dependent on the renderer
    mpDevice = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, true, nullptr);

    // Checking if the device was properly made
    if (!mpDevice)
    {
        std::cout << "Failed to create GPU Device with errors: " << SDL_GetError() << std::endl;
        return false;
    }

    // Claiming the window for the GPU device
    if (!SDL_ClaimWindowForGPUDevice(mpDevice, mpWindow))
    {
        std::cout << "Failed to claim the window for the GPU device with error: " << SDL_GetError() << std::endl;
        return false;
    }

    // Initializing the game object buffer
    mpBuildBuffer = new BuildGraphicsBuffer();
    if (mpBuildBuffer->init())
    {
        std::cout << "Failed to initialize the Game Object Buffer" << std::endl;
        return false;
    }

    // Setting width & height
    setDisplayDimensions(width, height);

    // Updating initialized member variable
    mInitialized = true;

    // Returning true for succesful initiailiztion
    return true;

}
void BuildGraphicsDevice::cleanup()
{
    // Destroying the GPU Device and Window in proper order
    SDL_ReleaseWindowFromGPUDevice(mpDevice, mpWindow);
    SDL_DestroyWindow(mpWindow);
    SDL_DestroyGPUDevice(mpDevice);

    // Quitting SDL
    SDL_Quit();

    // Reseting initialized bool
    mInitialized = false;
}


// Buffer Function definitions
void BuildGraphicsDevice::updateBufferSizing()
{
    // Checking that the buffer exists
    if (!mpBuildBuffer)
        return;

    // Otherwise, update the dimensions/size of the graphics buffer
    mpBuildBuffer->setDisplayPosition(smath::vec3(0), mDisplayDimensions);
}
void BuildGraphicsDevice::drawBuffer()
{
    // Checking that the buffer exists
    if (!mpBuildBuffer)
        return;

    // Making the GPU Device easier to type out
    SDL_GPUDevice* device = getDevice();

    // Waiting for GPU Idle
    SDL_WaitForGPUIdle(device);

    // * ---------------------- *
    // |  Stage 1: Upload Data  |
    // * ---------------------- *

    // Acquiring the command buffer for uploading
    SDL_GPUCommandBuffer* commandBuffer = SDL_AcquireGPUCommandBuffer(device);
    if (commandBuffer == nullptr)
    {
        std::cout << "Failed to acquire upload command buffer with errors: " << SDL_GetError() << std::endl;
        return;
    }

    // Updating the buffer
    mpBuildBuffer->drawToTexture();


    // * -------------------- *
    // |  Stage 2: Rendering  |
    // * -------------------- *

    // Acquiring the swapchain texture
    SDL_GPUTexture* swapchainTexture;
    if (!SDL_WaitAndAcquireGPUSwapchainTexture(commandBuffer, getWindow(), &swapchainTexture, nullptr, nullptr))
    {
        std::cout << "Failed to aquire swapchain texture with errors: " << SDL_GetError() << std::endl;
        SDL_CancelGPUCommandBuffer(commandBuffer);
        return;
    }

    // If swapchain properly acquired, run the actual rendering
    if (swapchainTexture)
    {
        // Setting color target info
        SDL_GPUColorTargetInfo colorTargetInfo =
        {
            .texture = swapchainTexture,
            .clear_color = { 0.15f, 0.15f, 0.15f, 1.0f },
            .load_op = SDL_GPU_LOADOP_CLEAR,
            .store_op = SDL_GPU_STOREOP_STORE
        };

        // Starting render pass
        SDL_GPURenderPass* renderPass = SDL_BeginGPURenderPass(commandBuffer, &colorTargetInfo, 1, nullptr);
        if (!renderPass)
        {
            std::cout << "Failed to begin the render pass with errors: " << SDL_GetError() << std::endl;
            return;
        }

        // Actually drawing the buffer
        mpBuildBuffer->drawBuffer(commandBuffer, renderPass);

        // Ending the render pass and submitting the command buffer
        SDL_EndGPURenderPass(renderPass);
        SDL_SubmitGPUCommandBuffer(commandBuffer);
    }

}