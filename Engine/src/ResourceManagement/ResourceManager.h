#ifndef RESOURCE_MANAGER
#pragma once

#include <string>
#include "MaterialManager.h"
#include "ShaderManager.h"

// Class that contains the underlying architecture and software loop (singleton)
class ResourceManager
{
public:
	// Singleton Instance Functions
	static ResourceManager* createInstance();
	static ResourceManager* getInstance();
	static void destroyInstance();

	// Enum for resource types
	enum ResourceType { RESOURCE_MATERIAL, RESOURCE_BEHAVIOUR, RESOURCE_AUDIO };

	// Management Functions
	bool init(const std::string& rootPath);
	void cleanup();

	// Material Manager Functions
	MaterialWrapper* getMaterial(uint16_t materialID);
	SDL_GPUGraphicsPipeline* getBasicMaterialPipeline();
	//bool addMaterial(Material* material);
	void createNewMaterial();
	void removeMaterial(uint16_t materialID);
	MaterialManager* getMaterialManager() { return &mMaterialManager; }

	// Shader Manager Functions
	Shader* getShader(uint16_t shaderID);
	uint16_t addShader(Shader* shader);
	void createNewShader();
	void removeShader(uint16_t shaderID);
	std::string getShaderFilepath(const std::string& filename = "");
	ShaderManager* getShaderManager() { return &mShaderManager; }

	// Misc. Getters
	std::string getSceneFilepath() const { return mProjectRoot + mSceneFilename; }

private:
	// Private Constructor & Deconstructor
	ResourceManager() {}
	~ResourceManager() { cleanup(); }

	// Singleton Instance
	static ResourceManager* mpInstance;

	// Various Data Manager pointers
	MaterialManager mMaterialManager;
	ShaderManager mShaderManager;

	// Filepath constants
	std::string mProjectRoot = "";
	const std::string mSceneFilename = "scene.json";
};

#endif // !RESOURCE_MANAGER
