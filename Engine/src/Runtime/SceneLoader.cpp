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

    auto camData = data.at("Camera");

    // Getting the behavior camera information
    Behavior::mCamera.mPosition = smath::vec2(camData["PosX"].get<float>(), camData["PosY"].get<float>());
    Behavior::mCamera.mScale = camData["Scale"].get<float>();
    Behavior::mCamera.mRotation = camData["Rotation"].get<float>();
    Behavior::mCamera.mBackgroundColor = smath::vec3(
        camData["BackgroundColor"]["R"].get<float>(),
        camData["BackgroundColor"]["G"].get<float>(),
        camData["BackgroundColor"]["B"].get<float>()
    );

    // Clearing the map
    tempHierarchyIDMap.clear();

    // Closing the file
    inputFile.close();
}
void SceneLoader::saveScene(SceneManager* scene, const std::string& jsonFilepath)
{
    // Creating an ostream for the json file
    std::ofstream outputFile(jsonFilepath);
    if (!outputFile)
    {
        std::cout << "Could not create scene json file at " << jsonFilepath << std::endl;
        return;
    }

    // Creating the json object to be saved to
    json data = { {"Objects", json::array()}, { "Camera", { {"BackgroundColor", {} }}} };

    // Creating a map for hierarchy id's and object pointers
    std::unordered_map<GameObject*, int> tempHierarchyIDMap;
    tempHierarchyIDMap.insert({ scene->getRootObject(), 0 });
    int nextID = 1;

    // Looping through each object in the scene and adding it to the json
    for (int i = 0; i < scene->getObjectCount(); i++)
    {
        // Getting the object, skipping if null
        GameObject* object = scene->getObjectAt(i);
        if (!object)
            continue;

        // Adding the object to the map
        tempHierarchyIDMap.insert({ object, nextID });

        // Creating the json item for the object
        json item =
        {
            { "ID",       nextID },
            { "Name",     object->getObjectData()->mName },
            { "Behavior", object->getBehavior()->getBehaviorType() },
            { "Material", object->getMaterialKey() },
            { "PosX",     object->getObjectData()->mTransform.mPosition.x },
            { "PosY",     object->getObjectData()->mTransform.mPosition.y },
            { "ScaleX",   object->getObjectData()->mTransform.mScale.x },
            { "ScaleY",   object->getObjectData()->mTransform.mScale.y },
            { "Rotation", object->getObjectData()->mTransform.mRotation },
            { "Layer",    object->getObjectData()->mTransform.mLayer }
        };

        // Adding the item to the object array
        data["Objects"].push_back(std::move(item));

        // Increasing the next object ID
        nextID++;
    }

    // After all objects have been added, loop back through to set the parent IDs
    for (int i = 0; i < scene->getObjectCount(); i++)
    {
        // Getting the object, skipping if null
        GameObject* object = scene->getObjectAt(i);
        if (!object)
            continue;

        // If the object's parent is contained in the hierarchy map, write it to the object item in the json data
        if (tempHierarchyIDMap.contains(object->getParent()))
        {
            data["Objects"].at(i)["Parent"] = tempHierarchyIDMap.at(object->getParent());
        }

        // Otherwise, just set the parent id to be zero
        else
        {
            data["Objects"].at(i)["Parent"] = 0;
        }
    }

    // Saving the behavior camera background color
    data["Camera"]["PosX"] = Behavior::mCamera.mPosition.x;
    data["Camera"]["PosY"] = Behavior::mCamera.mPosition.y;
    data["Camera"]["Scale"] = Behavior::mCamera.mScale;
    data["Camera"]["Rotation"] = Behavior::mCamera.mRotation;
    data["Camera"]["BackgroundColor"]["R"] = Behavior::mCamera.mBackgroundColor.x;
    data["Camera"]["BackgroundColor"]["G"] = Behavior::mCamera.mBackgroundColor.y;
    data["Camera"]["BackgroundColor"]["B"] = Behavior::mCamera.mBackgroundColor.z;

    // Writing the json data to the ostream
    outputFile << data.dump(4);
}