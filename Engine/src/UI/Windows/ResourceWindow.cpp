#include "ResourceWindow.h"

// Element related functions
void ResourceWindow::createBaseFolders()
{
	// Resetting selected resource
	if (mpSelectedResource)
	{
		mpSelectedResource->setSelected(false);
		mpSelectedResource = nullptr;
	}
	// Clearing elements
	removeAllElements();

	// Defining the size of the elements
	float elementSize = mExplorerQuad.h * 0.5f;

	// Spawning in two folders, one for shaders and the other for materials
	addElement(new FolderUIResource(
		UIQuad(mExplorerQuad.TopLeft(), smath::vec2(elementSize)),
		FolderUIResource::UI_FOLDER_SHADER
	));
	addElement(new FolderUIResource(
		UIQuad(mExplorerQuad.TopLeft() + smath::vec2(elementSize, 0.0f), smath::vec2(elementSize)),
		FolderUIResource::UI_FOLDER_MATERIAL
	));
}
void ResourceWindow::createShaderElements()
{
	// Resetting selected resource
	if (mpSelectedResource)
	{
		mpSelectedResource->setSelected(false);
		mpSelectedResource = nullptr;
	}
	// Clearing elements
	removeAllElements();

	// Making Renderer & UI scale more accessible
	GraphicsRenderer* renderer = GraphicsDevice::getInstance()->getRenderer();
	float uiScale = renderer->getUIScale();

	// Defining the size of the elements
	float elementSize = uiScale * 125.0f;

	// Spawning in the return folder
	addElement(new FolderUIResource(
		UIQuad(mExplorerQuad.TopLeft(), smath::vec2(elementSize)),
		FolderUIResource::UI_FOLDER_RETURN
	));

	// Trying to access the shader manager
	ShaderManager* manager = ResourceManager::getInstance()->getShaderManager();
	if (!manager)
		return;

	// Creating a shader resource element for every shader in the shader manager
	smath::ivec2 index = smath::ivec2(0, 0);
	for (auto shader : *(manager->getShadersMap()))
	{
		// Increasing horizontalIndex 
		index.x++;

		// Checking if should move onto the next row
		if (index.x * elementSize > mPosition.getWidth())
		{
			index.x = 0;
			index.y++;
		}

		// Creating the quad for the element
		UIQuad elementQuad = UIQuad(
			mExplorerQuad.TopLeft() + index * elementSize,
			smath::vec2(elementSize)
		);

		// Adding the element
		addElement(new ShaderUIResource(elementQuad, shader.first));
	}

	// Adding a button for creating a material
	addElement(new ImageButton(UIQuad(
		mExplorerQuad.BottomRight() - smath::vec2(uiScale * 55),
		smath::vec2(uiScale * 50)),
		"Add_Symbol", new Event(EVENT_SOFTWARE_CREATE_SHADER)));

	// Adding a button for deleting the active shader
	addElement(new ImageButton(UIQuad(
		mExplorerQuad.BottomRight() - smath::vec2(uiScale * 110, uiScale * 55),
		smath::vec2(uiScale * 50)),
		"Trash_Symbol", new Event(EVENT_SOFTWARE_DELETE_SHADER)));
}
void ResourceWindow::createMaterialElements()
{
	// Resetting selected resource
	if (mpSelectedResource)
	{
		mpSelectedResource->setSelected(false);
		mpSelectedResource = nullptr;
	}
	// Clearing elements
	removeAllElements();

	// Making Renderer & UI scale more accessible
	GraphicsRenderer* renderer = GraphicsDevice::getInstance()->getRenderer();
	float uiScale = renderer->getUIScale();

	// Defining the size of the elements
	float elementSize = uiScale * 125.0f;

	// Spawning in the return folder
	addElement(new FolderUIResource(
		UIQuad(mExplorerQuad.TopLeft(), smath::vec2(elementSize)),
		FolderUIResource::UI_FOLDER_RETURN
	));

	// Trying to access the material manager
	MaterialManager* manager = ResourceManager::getInstance()->getMaterialManager();
	if (!manager)
		return;

	// Creating a material resource element for every material in the material manager
	smath::ivec2 index = smath::ivec2(0, 0);
	for (auto material : *(manager->getMaterialMap()))
	{
		// Increasing horizontalIndex 
		index.x++;

		// Checking if should move onto the next row
		if (index.x * elementSize > mPosition.getWidth())
		{
			index.x = 0;
			index.y++;
		}

		// Creating the quad for the element
		UIQuad elementQuad = UIQuad(
			mExplorerQuad.TopLeft() + index * elementSize,
			smath::vec2(elementSize)
		);

		// Adding the element
		addElement(new MaterialUIResource(elementQuad, material.first));
	}

	// Adding a button for creating a material
	addElement(new ImageButton(UIQuad(
		mExplorerQuad.BottomRight() - smath::vec2(uiScale * 55),
		smath::vec2(uiScale * 50)),
	"Add_Symbol", new Event(EVENT_SOFTWARE_CREATE_MATERIAL)));


	// Adding a button for deleting the active material
	addElement(new ImageButton(UIQuad(
		mExplorerQuad.BottomRight() - smath::vec2(uiScale * 110, uiScale * 55),
		smath::vec2(uiScale * 50)),
		"Trash_Symbol", new Event(EVENT_SOFTWARE_DELETE_MATERIAL)));
}

// Event listener spawning function
void ResourceWindow::addEvents()
{
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_FOLDER_OPEN, this);
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_RETURN_BASE_FOLDERS, this);
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_SELECT_RESOURCE, this);
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_UPDATE_RESOURCE_NAMES, this);
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_CREATE_MATERIAL, this);
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_CREATE_SHADER, this);
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_DELETE_MATERIAL, this);
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_DELETE_SHADER, this);
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_OPEN_SHADERCODE, this);
}

// Change State Function
void ResourceWindow::changeState(ExplorerState state)
{
	// Changoing ui and state
	switch (state)
	{
	case (int)FolderUIResource::UI_FOLDER_RETURN:
		mState = ResourceWindow::EXPLORER_BASE;
		createBaseFolders();
		mWindowName = "Resources";
		break;

	case (int)FolderUIResource::UI_FOLDER_SHADER:
		mState = ResourceWindow::EXPLORER_SHADERS;
		createShaderElements();
		mWindowName = "Resources - Shaders";
		break;

	case (int)FolderUIResource::UI_FOLDER_MATERIAL:
		mState = ResourceWindow::EXPLORER_MATERIALS;
		createMaterialElements();
		mWindowName = "Resources - Materials";
		break;
	}
}

// Override functions (UIWindow)
void ResourceWindow::OpenWindow()
{
	// Does nothing yet
}
void ResourceWindow::CloseWindow() 
{
    // Does nothing yet
}
void ResourceWindow::ResizeWindow() 
{
	// Getting ui scale
	float uiScale = GraphicsDevice::getInstance()->getRenderer()->getUIScale();

    // Define the size of the "file" explorer
	mExplorerQuad = UIQuad(
		uiScale * 5 + mPosition.getXOffset(), uiScale * 40 + mPosition.getYOffset(),
		mPosition.getWidth() - (uiScale * 10), mPosition.getHeight() - (uiScale * 45)
	);


	// Checking which ui to generate
	switch (mState)
	{
	case EXPLORER_BASE:
		createBaseFolders();
		break;

	case EXPLORER_SHADERS:
		createShaderElements();
		break;

	case EXPLORER_MATERIALS:
		createMaterialElements();
		break;
	}
}
void ResourceWindow::DrawWindow(GraphicsRenderer* renderer) 
{
	// Setting the viewport
	renderer->setNewViewport(mPosition.getRect());

	// Drawing the background 
	renderer->addRectangle(mPosition.getRect(), 0.0f, smath::Color(0.25f));

	// Drawing the window title text
	renderer->addText(mWindowName, smath::vec2(5, 25) * renderer->getUIScale() + mPosition.getOffset(), 0.01f, renderer->getTextSize(TEXT_LARGE));

	// Drawing the line under the text
	renderer->addLine(
		smath::vec2(5, 35) * renderer->getUIScale() + mPosition.getOffset(),
		smath::vec2(mPosition.getWidth(), 0.0f) + smath::vec2(-5, 35) * renderer->getUIScale() + mPosition.getOffset(),
		0.01f, smath::Color(0.2f), 3.0f
	);

	// Drawing a background to the histogram
	renderer->addRectangle(mExplorerQuad.getSDL_FRect(), 0.01f, smath::Color(0.2f));

	// Drawing all elements
	for (UIElement* element : mpElements)
	{
		element->drawElement(renderer, 0.03f);
	}
}


// Override function definitions (EventListener)
void ResourceWindow::handleEvent(const Event& event)
{
	// Checking if the event is the right type
	if (event.getType() == EVENT_SOFTWARE_FOLDER_OPEN)
	{
		// Casting the event
		const IntValueEvent castEvent = static_cast<const IntValueEvent&>(event);

		// Checking which folder was opened
		changeState((ExplorerState)castEvent.getIntValue());

	}
	else if (event.getType() == EVENT_SOFTWARE_RETURN_BASE_FOLDERS)
	{
		mState = ResourceWindow::EXPLORER_BASE;
		createBaseFolders();
	}
	else if (event.getType() == EVENT_SOFTWARE_SELECT_RESOURCE)
	{
		// Casting the event
		const ResourceSelectionEvent castEvent = static_cast<const ResourceSelectionEvent&>(event);

		// Resetting the old selected resource's boolean (if it still exists)
		if (mpSelectedResource)
			mpSelectedResource->setSelected(false);

		// Setting the new selected resource
		mpSelectedResource = castEvent.getResource();

		// If the selected resource isn't null, set it's selected bool
		if (mpSelectedResource)
			mpSelectedResource->setSelected(true);
	}
	else if (event.getType() == EVENT_SOFTWARE_UPDATE_RESOURCE_NAMES)
	{
		// Looping through all resource elements and updating their names
		for (UIElement* element : mpElements)
		{
			if (element->getType() == UI_RESOURCE)
			{
				static_cast<UIResource*>(element)->updateName();
			}
		}
	}
	else if (event.getType() == EVENT_SOFTWARE_CREATE_MATERIAL)
	{
		// Telling the resource manager to create a new material
		ResourceManager::getInstance()->createNewMaterial();

		// Updating the explorer display
		changeState(EXPLORER_MATERIALS);

	}
	else if (event.getType() == EVENT_SOFTWARE_CREATE_SHADER)
	{
		// Telling the resource manager to create a new shader
		ResourceManager::getInstance()->createNewShader();


		// Updating the explorer display
		changeState(EXPLORER_SHADERS);
	}
	else if (event.getType() == EVENT_SOFTWARE_DELETE_MATERIAL)
	{
		// Checking if there is no selected resource
		if (!mpSelectedResource)
			return; // No resource, return out!

		// Checking if the actively selected resource is a material
		if (mpSelectedResource->getResourceType() == UIResource::UI_MATERIAL_FILE)
		{
			// Calling the delete function of the resource
			mpSelectedResource->deleteResource();

			// Resetting the selected resource
			mpSelectedResource = nullptr;

			// Recreating UI
			changeState(EXPLORER_MATERIALS);
		}
	}
	else if (event.getType() == EVENT_SOFTWARE_DELETE_SHADER)
	{
		// Checking if there is no selected resource
		if (!mpSelectedResource)
			return; // No resource, return out!

		// Checking if the actively selected resource is a shader
		if (mpSelectedResource->getResourceType() == UIResource::UI_SHADER_FILE)
		{
			// Calling the delete function of the resource
			mpSelectedResource->deleteResource();

			// Resetting the selected resource
			mpSelectedResource = nullptr;

			// Recreating UI
			changeState(EXPLORER_SHADERS);
		}
	}
}