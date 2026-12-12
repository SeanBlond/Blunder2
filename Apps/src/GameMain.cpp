#include <Blunder/Builder.h>

int main(int argc, char* argv[])
{
    // Creating the BlunderBuild Software Instance
    if (!(BlunderBuild::createInstance()->init()))
    {
        // Exiting program if failed initialization
        std::cout << "Failed to initialize BlunderBuild2, exiting program" << std::endl;
    }
    else
    {
        // Running Software loop on succesful initialization
        BlunderBuild::getInstance()->runLoop();
    }

    // Destroying BlunderBuild instance
    BlunderBuild::destroyInstance();

    // Destroying other singletons that worked with BlunderBuild
    ResourceManager::destroyInstance();
    EventSystem::destroyInstance();
    ShaderCross::destroyInstance();
    BuildGraphicsDevice::destroyInstance();

    system("pause");
    return 0;
}