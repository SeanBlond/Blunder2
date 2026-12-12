#ifndef BLUNDER
#pragma once

#include <string>
#include <Objects/Objects.h>
#include <Game/Game.h>
#include "SceneLoader.h"
#include "../UI/UI.h"
#include "../Input/Input.h"
#include "../Input/KeyMap.h"
#include "../ResourceManagement/ResourceManager.h"
#include "../graphics/GraphicsDevice.h"
#include "../graphics/ShaderCross.h"
#include "../Runtime/WindowManagement.h"


// Class that contains the underlying architecture and software loop (singleton)
class Blunder : public EventListener
{
public:
	// Singleton Instance Functions
	static Blunder* createInstance();
	static Blunder* getInstance();
	static void destroyInstance();

	// Management Functions
	bool init(const unsigned int& width = 1600, const unsigned int& height = 900);
	void runLoop();
	void cleanup();

	// Event Handling Function
	void handleEvent(const Event& event) override;

private:
	// Private Constructor & Deconstructor
	Blunder() {}
	~Blunder() { cleanup(); }

	// Singleton Instance
	static Blunder* mpInstance;

	// Software Managers
	WindowManager mWindowManager;
	InputSystem mInputSystem;
	KeyMap mUniversalKeyMap;
	SceneManager mSceneManager;

	// Constant filepaths
	const std::string UI_TEXTURE_ATLAS_COORDS = "resources/UI/UITextureAtlasCoords.txt";
	const std::string UI_TEXTURE_ATLAS_IMAGE =  "resources/UI/UITextureAtlas.png";
	const std::string TEXT_TEXTURE_ATLAS_COORDS = "resources/UI/Lato-Regular-Bitmap.fnt";
	const std::string TEXT_TEXTURE_ATLAS_IMAGE =  "resources/UI/Lato-Regular-Bitmap.png";
	const std::string UNIVERSAL_KEYMAP_FILE =  "resources/keymap/universal.keymap";
	const std::string PROJECT_ROOT = "../../Project/";

	bool mRunning = false;
};

#endif // !BLUNDER
