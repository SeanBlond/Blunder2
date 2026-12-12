#include "SceneLoader.h"
#include "../ResourceManagement/ResourceManager.h"

// Making the json library a little easier to access
using json = nlohmann::json;

// Function definitions for loading/saving scenes
void SceneLoader::loadScene(SceneManager* scene, const std::string& jsonFilepath)
{
    // Checking if the filepath is valid
    std::ifstream inputFile(jsonFilepath);
    if (!inputFile)
    {
        std::cout << "Could not load scene JSON from file " << jsonFilepath << std::endl;
        return;
    }

    // Loading in the json data
    const auto data = json::parse(inputFile);

    // Creating a map for hierarchy id's and object pointers
    std::unordered_map<int, GameObject*> tempHierarchyIDMap;
    tempHierarchyIDMap.insert({ 0, scene->getRootObject() });

    // Looping through every object in the json file
    for (const auto& item : data.at("Objects"))
    {
        // Reading object name
        std::string objectName = item.at("Name").get<std::string>();

        // If object name is blank, skip this object
        if (objectName == "")
            continue;

        // Defining a transform that will get filled out
        smath::transform2D objectTransform;
        objectTransform.mPosition = smath::vec2(
            item.at("PosX").get<float>(),
            item.at("PosY").get<float>()
        );
        objectTransform.mScale = smath::vec2(
            item.at("ScaleX").get<float>(),
            item.at("ScaleY").get<float>()
        );
        objectTransform.mRotation = item.at("Rotation").get<float>();
        objectTransform.mLayer = item.at("Layer").get<int>();

        // Creating the game object
        GameObject* newObject = scene->createGameObject(objectName, objectTransform);

        // (potentially) adding the object to the map based on it's ID
        int objectID = item.at("ID").get<int>();
        if (!tempHierarchyIDMap.contains(objectID))
        {
            tempHierarchyIDMap.insert({ objectID, newObject });
        }

        // Setting the parent of the new object
        int parentID = item.at("Parent").get<int>();
        if (parentID != objectID && tempHierarchyIDMap.contains(parentID))
        {
            newObject->setParent(tempHierarchyIDMap.at(parentID));
        }

        // Setting the behavior of the object
        int behaviorID = item.at("Behavior").get<int>();
        newObject->changeBehavior(Game::getBehaviorFromType((Game::BehaviorType)behaviorID));

        // Setting the material of the object
        int materialID = item.at("Material").get<uint16_t>();
        MaterialWrapper* material = ResourceManager::getInstance()->getMaterial(materialID);
        if (material)
            newObject->setMaterial(material->getMaterial());
    }

    // Clearing the map
    tempHierarchyIDMap.clear();

    // Closing the file
    inputFile.close();
}
void SceneLoader::saveScene(SceneManager* scene, const std::string& jsonFilepath)
{

}