#include "ShaderManager.h"

// Data management function definitions
bool ShaderManager::init(const std::string& projectRoot)
{
    // Storing the filepath
    mProjectRootPath = projectRoot;

    // Loading in the shaders from the file
    loadShadersFromFile();

    // Return true for succesful initilization
    return true;
}
void ShaderManager::cleanup()
{
    // Saving the shaders
    saveShadersToFile();

    // Looping through all materials in the map and deallocating them
    for (auto shader : mpShadersMap)
    {
        delete shader.second;
        shader.second = nullptr;
    }
    mpShadersMap.clear();
}

// Shader loading & saving definitions
void ShaderManager::loadShadersFromFile()
{
    // Attempting to load the shaders filepath
    std::ifstream shaderFile(getShadersListFilepath());

    // Checking if the shader filepath exists
    if (!shaderFile)
    {
        std::cout << "Shaders file does not exist, could not load any :(" << std::endl;
        return;
    }

    // File succesfully loaded, looping through it to load shaders
    while (!(shaderFile.eof()))
    {
        // Trying to read a shader key
        std::string tempString;
        shaderFile >> tempString;
        uint16_t readValue;

        // Checking if the read value is just a new line
        if ((int)tempString[0] == 0)
            continue; // Continue to next iteration (should be the last one)

        // Reading the int value
        try
        {
            readValue = (uint16_t)std::stoi(tempString);
        }
        catch (const std::invalid_argument& e)
        {
            std::cout << "Shaders file improperly formatted, resulting in error: " << e.what() << std::endl;
            break;
        }
        catch (const std::out_of_range& e)
        {
            std::cout << "Shaders file improperly formatted, resulting in error: " << e.what() << std::endl;
            break;
        }

        // Finding the shader filepath
        std::string shaderFilename;
        std::getline(shaderFile, shaderFilename);
        shaderFilename = shaderFilename.substr(1);

        // Checking if the shader filepath exists
        std::filesystem::path tempPath(getShadercodeFilepath(shaderFilename));
        if (!std::filesystem::exists(tempPath))
            continue; // Shadercode file already exists, skip!

        // Checking if the key already exists
        if (mpShadersMap.find(readValue) != mpShadersMap.end())
            continue; // Key already used, skip over this shader

        // Otherwise, create a new shader and (should it not be null) add it to the map
        Shader* newShader = new Shader(shaderFilename);
        if (!newShader) { continue; }
        mpShadersMap.insert({ readValue, newShader });
    }

    // Closing the file
    shaderFile.close();
}
void ShaderManager::saveShadersToFile()
{
    // Creating a file to save the materials & keys to
    std::ofstream outputFile(getShadersListFilepath());

    // Looping through each material & key and saving it to the file (as well as saving the individual materials to their files)
    for (auto pair : mpShadersMap)
    {
        // Storing the material map data
        outputFile << pair.first << ' ' << pair.second->getShaderFilename() << std::endl;
    }
}

// Shaders map function definitions
uint16_t ShaderManager::addShader(Shader* newShader)
{
    // If the shader is null, return out
    if (!newShader)
        return 0;

    // Generating a new key for the shader
    int newKey = generateNewKey();

    // If the key isn't 0, add the shader
    if (newKey != 0)
        mpShadersMap.insert({ newKey, newShader });

    return newKey;
}
void ShaderManager::createNewShader()
{
    std::string shaderName = "New Shader.hlsl";
    for (int i = 0; i <= 50; i++)
    {
        // If this is the 51st iteration, just return out
        if (i == 50)
            return;

        // Checking if there is a shader with the name "New Shader (i)"
        bool shaderFine = true;
        for (auto pair : mpShadersMap)
        {
            if (shaderName == pair.second->getShaderFilename())
            {
                shaderFine = false;
                break;
            }
        }
        if (!shaderFine)
        {
            // There is, choose new name
            shaderName = "New Shader " + std::to_string(i) + ".hlsl";
        }
        else
        {
            // There is not, break out of loop
            break;
        }
    }

    // Trying to get a key for the shader
    uint16_t newKey = generateNewKey();

    // Checking if the key is valid
    if (newKey == 0)
        return;

    // Attempting to create the shader file
    std::ofstream shaderFile(getShadercodeFilepath(shaderName));

    // If the file could not be created, return out
    if (!shaderFile)
        return;

    // Otherwise, write in the mainColor function
    shaderFile <<
        "// Main Function" << std::endl <<
        "float4 mainColor(Input input) \n{\n    return float4(1.0, 1.0, 1.0, 1.0);\n};" << std::endl;

    // Creating a new basic shader with the name
    Shader* newShader = new Shader(shaderName);

    // Adding the shader (if it's valid)
    if (newShader)
        mpShadersMap.insert({ newKey, newShader });
}
void ShaderManager::removeShader(const uint16_t& shaderKey)
{
    // Getting the shader
    Shader* shader = getShader(shaderKey);

    // Deleting the shader file (if the shader exists)
    if (shader)
    {
        std::filesystem::remove(getShadercodeFilepath(shader->getShaderFilename()));
    }

    // Deallocating the shader
    delete shader;
    shader = nullptr;

    // Attempting to erase a shader at a key (that might or might not exist)
    mpShadersMap.erase(shaderKey);
}
Shader* ShaderManager::getShader(const uint16_t& shaderKey)
{
    // Finding the shader (if it exists)
    auto shader = mpShadersMap.find(shaderKey);

    // If the shader doesn't exist, return null
    if (shader == mpShadersMap.end())
        return nullptr;

    // Returnning the succesfully found shader
    return shader->second;
}


// Function definitions for generating unique keys for newly created shaders
uint16_t ShaderManager::generateNewKey()
{
    // Updating the smath::random seed
    smath::Random::updateSeed();

    // Looping until a random number that isn't already used or isn't 0 or 1
    // After 100 iterations, the function will return 0, which means a key couldn't be found
    for (int i = 0; i < 100; i++)
    {
        // Generating random number
        uint16_t potentialKey = (uint16_t)smath::Random::getRandomInt();

        // Checking random number
        if (!(mpShadersMap.contains(potentialKey)) && (potentialKey != 0 && potentialKey != 1))
            return potentialKey;
    }

    // Returning 0
    return 0;
}