#ifndef WINDOW_MANAGEMENT
#pragma once

#include "../UI/UI.h"
#include "LockedWindow.h"
#include "../Events/EventListener.h"
#include "../Events/EventSystem.h"

class WindowManager : public EventListener
{
public:
	// Constructor & Deconstructor
	WindowManager() {}
	~WindowManager() { cleanup(); }

	// Event-related functions
	void handleEvent(const Event& event) override;

	// Management Functions
	bool init(const unsigned int& width, const unsigned int& height);
	void cleanup();

	// Getters
	LockedWindow* getRootWindow() { return mpRootWindow; }
	ViewportWindow* getViewport() { return mpViewport; }
	HierarchyWindow* getHierarchy() { return mpHierarchy; }
	ComponentWindow* getComponent() { return mpComponent; }
	MaterialWindow* getMaterial() { return mpMaterial; }
	ResourceWindow* getResource() { return mpResource; }

	// Runtime Functions
	void updateWindows(smath::vec2 screenDimensions);
	void drawWindows(GraphicsRenderer* renderer);
	UIElement* checkForElementCollision(smath::vec2 pos);

private:
	smath::vec2 mScreenDimensions;
	LockedWindow* mpRootWindow = nullptr;

	// UI Element Interaction Members
	UIElement* mClickedElement = nullptr;
	UIElement* mHighlightedElement = nullptr;
	TextInput* mActiveTextInput = nullptr;

	// Useful UI Windows 
	ViewportWindow* mpViewport = nullptr;
	HierarchyWindow* mpHierarchy = nullptr;
	ResourceWindow* mpResource = nullptr;
	ComponentWindow* mpComponent = nullptr;
	MaterialWindow* mpMaterial = nullptr;
	CameraWindow* mpCamera = nullptr;

	LockedWindow* mpActiveWindow = nullptr; // DO NOT DEALLOCATE THIS POINTER
};

#endif // !WINDOW_MANAGEMENT
