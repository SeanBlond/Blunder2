#include "ComponentWindow.h"

// Element related functions
void ComponentWindow::removeAllComponentGroups()
{
    // Looping through each component group and deallocating it
    for (ComponentUIGroup* compGroup : mpComponentGroups)
    {
        delete compGroup;
        compGroup = nullptr;
    }
    mpComponentGroups.clear();
}
void ComponentWindow::addComponentGroup(ComponentUIGroup* componentGroup)
{
	// Adding a dropdown button to the grou[
	componentGroup->mpElements.push_back(new ImageToggle(
		UIQuad(), &(componentGroup->mDroppedDown), 
		"Dropdown_True_Symbol", "Dropdown_False_Symbol", 
		new SoftwareRuntimeEvent(EVENT_SOFTWARE_COMPONENT_DROPDOWN)));

	// Creating the transform group
	mpComponentGroups.push_back(componentGroup);
}
void ComponentWindow::generateComponentGroups()
{
	// Deleting old components
	removeAllComponentGroups();

	// Checking if the referenced GameObject is valid
	if (!mpActiveObject || mpActiveObject->getDeallocated())
		return;

	// Making Renderer & UI scale more accessible
	GraphicsRenderer* renderer = GraphicsDevice::getInstance()->getRenderer();
	float uiScale = renderer->getUIScale();

	// Determining the starting y position of the component groups
	float yPos = 40 * uiScale + mPosition.getYOffset();

	// Creating the basic group
	ComponentUIGroup* basicGroup = generateBasicGroup(mpActiveObject->getObject(), uiScale, yPos);
	if (basicGroup)
		addComponentGroup(basicGroup);

	// Creating the transform group
	ComponentUIGroup* transformGroup = generateTransformGroup(mpActiveObject->getObject(), uiScale, yPos);
	if (transformGroup)
		addComponentGroup(transformGroup);

	// Creating the material group
	ComponentUIGroup* materialGroup = generateMaterialGroup(mpActiveObject->getObject(), uiScale, yPos);
	if (materialGroup)
		addComponentGroup(materialGroup);
}
void ComponentWindow::updateActiveObject()
{
	// Trying to access the active object
	mpActiveObject = (mpSceneManager ? mpSceneManager->getCurrentActiveObject() : nullptr);

	// Creating the UI for the object
	generateComponentGroups();
	updateComponentGroupPositions();
}
void ComponentWindow::updateComponentGroupPositions()
{
	// If there are no groups, do nothing
	if (mpComponentGroups.size() <= 0)
		return;

	// Making UI scale more accessible
	float uiScale = GraphicsDevice::getInstance()->getRenderer()->getUIScale();

	// Determining the starting y position of the component groups
	float yPos = 40 * uiScale + mPosition.getYOffset();

	// Looping through each component group and updating its position
	for (ComponentUIGroup* compGroup : mpComponentGroups)
	{
		compGroup->mQuad = UIQuad(
			smath::vec2(mPosition.getXOffset() + 5 * uiScale, yPos),
			smath::vec2(mPosition.getWidth() - 10 * uiScale, 40 * uiScale)
		);
		yPos += compGroup->mQuad.h + uiScale * 5;

		// If the group is dropped down, update the position of all its elements
		if (compGroup->mDroppedDown)
		{

			for (int i = 0; i < compGroup->mpElements.size() - 1; i++)
			{
				// Defining the element
				UIElement* element = compGroup->mpElements[i];

				// Setting position
				element->setQuad(UIQuad(
					smath::vec2(mPosition.getXOffset() + 10 * uiScale, yPos),
					smath::vec2(mPosition.getWidth() - 20 * uiScale, 40 * uiScale)
				));

				// Updating interactable
				element->generateInteractable();

				// Updating yPos
				yPos += element->getQuad().h + uiScale * 5;
			}

			// Adding a little offset before the next component group
			yPos += uiScale * 5;
		}

		// Updating the position of the dropdown
		UIElement* dropdown = compGroup->mpElements.back();
		dropdown->setQuad(UIQuad(
			compGroup->mQuad.TopLeft() + compGroup->mQuad.h * 0.125f,
			smath::vec2(compGroup->mQuad.h * 0.75f)
		));
	}
}
UIElement* ComponentWindow::getElementAtPos(smath::ivec2 position)
{
	// Looping through each element in each component group to check for collisions
	for (ComponentUIGroup* compGroup : mpComponentGroups)
	{
		// Checking the dropdown of the comp group
		UIElement* dropdown = compGroup->mpElements.back();
		if (dropdown->checkCollision(position))
			return dropdown;

		// If comp group is not dropped down, skip it!
		if (!(compGroup->mDroppedDown))
			continue;


		for (UIElement* element : compGroup->mpElements)
		{
			if (element->checkCollision(position))
			{
				return element;
			}
		}
	}

	// Looping through each element to check for collisions
	for (UIElement* element : mpElements)
	{
		if (element->checkCollision(position))
		{
			return element;
		}
	}

	// No collision detected, return null
	return nullptr;
}
void ComponentWindow::addEvents()
{
	// Adding event listener
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_COMPONENT_DROPDOWN, this);
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_REMOVE_MATERIAL, this);
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_BEHAVIOR_CHANGED, this);
}

// Override functions (UIWindow)
void ComponentWindow::OpenWindow()
{
	// Generating component groups
	generateComponentGroups();

	// Updating the positions of all the component groups
	updateComponentGroupPositions();
}
void ComponentWindow::CloseWindow()
{
	// Does nothing yet
}
void ComponentWindow::ResizeWindow()
{
	// Updating position of component groups
	updateComponentGroupPositions();
}
void ComponentWindow::DrawWindow(GraphicsRenderer* renderer)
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

	// Keeping track of yPos for compGroups
	float uiScale = renderer->getUIScale();
	float yPos = 40 * uiScale + mPosition.getYOffset();

	// Checking if the active object has been deallocated
	if (mpComponentGroups.size() > 0 && (mpActiveObject && mpActiveObject->getDeallocated()))
	{
		// Destroy UI and return out
		removeAllComponentGroups();
		return;
	}

	// Looping through each component group and drawing it
	for (ComponentUIGroup* compGroup : mpComponentGroups)
	{
		// Drawing header rectangle for the group
		renderer->addRectangle(compGroup->mQuad.getSDL_FRect(), 0.02f, smath::Color(0.3f));
		renderer->addText(compGroup->mName, compGroup->mQuad.Center(), 0.03f, renderer->getTextSize(TEXT_LARGE), smath::Color(1), TEXT_H_CENTER, TEXT_V_MIDDLE);


		// If the group is dropped down, draw the elements
		if (compGroup->mDroppedDown)
		{
			// Drawing a rectangle around all the elements
			float borderHeight = (compGroup->mpElements.size() - 1) * (45 * uiScale) + (5 * uiScale);
			renderer->addRectangle(
				compGroup->mQuad.BottomLeft(),
				smath::vec2(compGroup->mQuad.w, borderHeight),
				0.03f, smath::Color(0.2f)
			);

			for (UIElement* element : compGroup->mpElements)
			{
				element->drawElement(renderer, 0.04f);
			}
		}
		else
		{
			// Only draw last element
			compGroup->mpElements.back()->drawElement(renderer, 0.04f);
		}
	}
}

// Override functions (EventListener)
void ComponentWindow::handleEvent(const Event& event)
{
	// Ensuring the propper event was received
	if (event.getType() == EVENT_SOFTWARE_COMPONENT_DROPDOWN)
	{
		// Updating component group positions
		updateComponentGroupPositions();
	}
	else if (event.getType() == EVENT_SOFTWARE_BEHAVIOR_CHANGED)
	{
		// Updating component groups to use the new behavior
		generateComponentGroups();
		updateComponentGroupPositions();
	}
	else if (event.getType() == EVENT_SOFTWARE_REMOVE_MATERIAL)
	{
		// Setting the gameobjects material to be null (if the objet exists)
		if (mpActiveObject->getObject())
		{
			// Setting material key
			mpActiveObject->getObject()->setMaterial(ResourceManager::getInstance()->getMaterial(0)->getMaterial());

			// Updating the material dropdown
			if (mpComponentGroups.size() >= 2)
			{
				// Getting the element
				UIElement* tempElement = mpComponentGroups[2]->mpElements[0];
				MaterialDropdown* dropdownElement = static_cast<MaterialDropdown*>(tempElement);

				// Updating the element
				dropdownElement->storeMaterialName();
			}
		}
	}
}

// Component Generation function definitions
ComponentUIGroup* ComponentWindow::generateBasicGroup(GameObject* gameObject, float uiScale, float& yPos)
{
	// If the game object is null, return null
	if (!gameObject)
		return nullptr;

	// Generating component group for the basic info and increasing yPos
	ComponentUIGroup* basicGroup = new ComponentUIGroup("Object");
	yPos += basicGroup->mQuad.h + uiScale * 5;

	// Adding text entry for name
	basicGroup->mpElements.push_back(new LabelledTextEntry(UIQuad(), "Name", &(gameObject->getObjectData()->mName)));
	yPos += basicGroup->mpElements.back()->getQuad().h + uiScale * 5;

	// Adding toggle for active
	basicGroup->mpElements.push_back(new LabelledToggle(UIQuad(), "Active", &(gameObject->mObjectActive)));
	yPos += basicGroup->mpElements.back()->getQuad().h + uiScale * 5;

	// If the scene isn't running, add a behavior dropdown
	if (mpSceneManager && !mpSceneManager->getSceneRunning())
	{
		basicGroup->mpElements.push_back(new BehaviorDropdown(UIQuad(), gameObject));
		yPos += basicGroup->mpElements.back()->getQuad().h + uiScale * 5;
	}

	// Returning the component group
	return basicGroup;
}
ComponentUIGroup* ComponentWindow::generateTransformGroup(GameObject* gameObject, float uiScale, float& yPos)
{
	// If the game object is null, return null
	if (!gameObject)
		return nullptr;

	// Generating component group for the transform and increasing yPos
	ComponentUIGroup* transformGroup = new ComponentUIGroup("Transform2D");
	yPos += transformGroup->mQuad.h + uiScale * 5;

	// Adding float2 entry for position
	transformGroup->mpElements.push_back(new Float2Entry(UIQuad(), "Position", &(gameObject->getObjectData()->mTransform.mPosition)));
	yPos += transformGroup->mpElements.back()->getQuad().h + uiScale * 5;

	// Adding float2 entry for scale
	transformGroup->mpElements.push_back(new Float2Entry(UIQuad(), "Scale", &(gameObject->getObjectData()->mTransform.mScale)));
	yPos += transformGroup->mpElements.back()->getQuad().h + uiScale * 5;

	// Adding float entry for rotation
	float* rotation = &(gameObject->getObjectData()->mTransform.mRotation);
	transformGroup->mpElements.push_back(new FloatEntry(UIQuad(), "Rotation", rotation));
	yPos += transformGroup->mpElements.back()->getQuad().h + uiScale * 5;

	// Adding int entry for layer
	int* layer = &(gameObject->getObjectData()->mTransform.mLayer);
	transformGroup->mpElements.push_back(new IntEntry(UIQuad(), "Layer", layer, 0, 255));
	yPos += transformGroup->mpElements.back()->getQuad().h + uiScale * 5;

	// Returning the new componenet group
	return transformGroup;
}
ComponentUIGroup* ComponentWindow::generateMaterialGroup(GameObject* gameObject, float uiScale, float& yPos)
{
	// If the game object is null, return null
	if (!gameObject)
		return nullptr;

	// Generating component group for the transform and increasing yPos
	ComponentUIGroup* materialGroup = new ComponentUIGroup("Material");
	yPos += materialGroup->mQuad.h + uiScale * 5;

	// Adding the material dropdown
	materialGroup->mpElements.push_back(new MaterialDropdown(UIQuad(), gameObject));

	// Returning the newly created group
	return materialGroup;
}