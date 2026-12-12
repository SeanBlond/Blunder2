#include "ResourceManager.h"

// Setting the mpInstance to be null
ResourceManager* ResourceManager::mpInstance = nullptr;

// Singleton Instance Functions Definitions
ResourceManager* ResourceManager::createInstance()
{
    // If the instance already exists, destroy it so it can be recreated
    if (mpInstance)
        destroyInstance();

    // Creating the instance
    mpInstance = new ResourceManager();

    // Returning the instance
    return mpInstance;
}
ResourceManager* ResourceManager::getInstance()
{
    // Creating the instance if it's not already
    if (!mpInstance)
        createInstance();

    // Returning the instance
    return mpInstance;
}
void ResourceManager::destroyInstance()
{
    // Deleting the instance and setting it to null
    delete mpInstance;
    mpInstance = nullptr;
}

// Management Functions
bool ResourceManager::init(const std::string& rootPath)
{
    // Defining the root path
    mProjectRoot = rootPath;

    // Initiailzaing the various managers
    bool successfulInit = true;
    successfulInit &= mShaderManager.init(mProjectRoot);
    successfulInit &= mMaterialManager.init(mProjectRoot);

    // Returning the outcome of the initializations
    return successfulInit;
}
void ResourceManager::cleanup()
{
    // Does nothing yet
}

// Material Manager Function definitions
MaterialWrapper* ResourceManager::getMaterial(uint16_t materialID)
{
    return mMaterialManager.getMaterial(materialID);
}
SDL_GPUGraphicsPipeline* ResourceManager::getBasicMaterialPipeline()
{
    return mMaterialManager.getBasicPipeline();
}
/*bool ResourceManager::addMaterial(Material* material)
{
    return mMaterialManager.addMaterial(material);
}*/
void ResourceManager::createNewMaterial()
{
    mMaterialManager.createNewMaterial();
}
void ResourceManager::removeMaterial(uint16_t materialID)
{
    mMaterialManager.removeMaterial(materialID);
}


// Shader Manager Function definitions
Shader* ResourceManager::getShader(uint16_t shaderID)
{
    return mShaderManager.getShader(shaderID);
}
uint16_t ResourceManager::addShader(Shader* shader)
{
    return mShaderManager.addShader(shader);
}
void ResourceManager::createNewShader()
{
    mShaderManager.createNewShader();
}
void ResourceManager::removeShader(uint16_t shaderID)
{
    mShaderManager.removeShader(shaderID);
}
std::string ResourceManager::getShaderFilepath(const std::string& filename)
{
    return mShaderManager.getShadercodeFilepath(filename);
}