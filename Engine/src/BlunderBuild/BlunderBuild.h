#ifndef BLUNDER_BUILD
#pragma once

#include <Objects/Objects.h>
#include <Game/Game.h>
#include "../graphics/ShaderCross.h"
#include "../graphics/GraphicsDevice.h"
#include "../Input/Input.h"
#include "../Input/KeyMap.h"
#include "../Runtime/SceneLoader.h"
#include "../ResourceManagement/ResourceManager.h"


// Class that contains the underlying architecture and software loop (singleton)
class BlunderBuild : public EventListener
{
public:
	// Singleton Instance Functions
	static BlunderBuild* createInstance();
	static BlunderBuild* getInstance();
	static void destroyInstance();

	// Management Functions
	bool init(const unsigned int& width = 1600, const unsigned int& height = 900);
	void runLoop();
	void cleanup();

	// Event Handling Function
	void handleEvent(const Event& event) override;

private:
	// Private Constructor & Deconstructor
	BlunderBuild() {}
	~BlunderBuild() { cleanup(); }

	// Singleton Instance
	static BlunderBuild* mpInstance;

	// Software Managers
	InputSystem mInputSystem;
	KeyMap mUniversalKeyMap;
	SceneManager mSceneManager;

	// Constant filepaths
	const std::string UNIVERSAL_KEYMAP_FILE = "resources/keymap/universal.keymap";
	const std::string PROJECT_ROOT = "resources/";

	bool mRunning = false;
};

#endif // !BLUNDER_BUILD
