#include "WindowManagement.h"

// * -------------------------- *
// |  Window Manager Functions  |
// * -------------------------- *

// Management Functions Definitions
bool WindowManager::init(const unsigned int& width, const unsigned int& height)
{
	// Defining screen size
	mScreenDimensions = smath::vec2((int)width, (int)height);

	// Creating the default windows
	mpViewport = new ViewportWindow();
	mpHierarchy = new HierarchyWindow(nullptr);
	mpResource = new ResourceWindow();
	mpComponent = new ComponentWindow(nullptr);
	mpMaterial = new MaterialWindow(nullptr);
	mpCamera = new CameraWindow();

	// Creating locked windows from the default windows
	mpRootWindow = new LockedWindow(mpViewport, nullptr, mScreenDimensions, LockedWindow::POS_NONE, GraphicsDevice::getInstance()->getRenderer()->getUIScale() * 3.0f);
	mpRootWindow->getActiveWindow()->OpenWindow();
	mpRootWindow->addLeftWindow(mpHierarchy, 0.25f);
	mpRootWindow->addBottomWindow(mpResource, 0.333f);
	mpRootWindow->addRightWindow(mpComponent, 0.25f);
	mpRootWindow->addRightWindow(mpMaterial, 0.25f);
	mpRootWindow->addRightWindow(mpCamera, 0.25f);

	// Add Event Listseners
	EventSystem::getInstance()->addListener(EVENT_MOUSE_MOVE, this);
	EventSystem::getInstance()->addListener(EVENT_MOUSE_DOWN, this);
	EventSystem::getInstance()->addListener(EVENT_MOUSE_UP, this);
	EventSystem::getInstance()->addListener(EVENT_TEXT_INPUT, this);
	EventSystem::getInstance()->addListener(EVENT_KEY_DOWN, this);
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_RESET_INTERACTION_ELEMENTS, this);
	EventSystem::getInstance()->addListener(EVENT_SOFTWARE_CHANGE_WINDOW, this);

	return true;
}
void WindowManager::cleanup()
{
	delete mpRootWindow;
	mpRootWindow = nullptr;
}

// Runtime Functions Definitions
void WindowManager::updateWindows(smath::vec2 screenDimensions)
{
	// Updating the value
	mScreenDimensions = screenDimensions;

	// Updating the window sizes
	mpRootWindow->setDimensions(screenDimensions);
}
void WindowManager::drawWindows(GraphicsRenderer* renderer)
{
	// Drawing the windows
	mpRootWindow->DrawWindows(renderer);

	// Setting the full viewport then drawing the buttons
	renderer->setNewViewport(GraphicsDevice::getInstance()->getDisplayRect());
	mpRootWindow->DrawWindowButtons(renderer);
}
UIElement* WindowManager::checkForElementCollision(smath::vec2 pos)
{
	// Checking through the root window
	return mpRootWindow->checkElementsForCollision(pos);
}

// Event-related functions
void WindowManager::handleEvent(const Event& event)
{
	// Doing different things depending on the event type
	if (event.getType() == EVENT_SOFTWARE_RESET_INTERACTION_ELEMENTS)
	{
		// If this event is received, the highlighted/clicked/persistent element has been deleted and must be reset here
		mHighlightedElement = mClickedElement = nullptr;
		mActiveTextInput = nullptr;
	}
	if (event.getType() == EVENT_SOFTWARE_CHANGE_WINDOW)
	{
		// Casting the event to the proper type
		const IntValueEvent castEvent = static_cast<const IntValueEvent&>(event);

		// Change the window of the active locked window
		if (mpActiveWindow)
			mpActiveWindow->setWindowIndex(castEvent.getIntValue());
	}
	else if (event.getType() == EVENT_MOUSE_MOVE)
	{
		// Casting the event
		MouseMoveEvent castEvent = static_cast<const MouseMoveEvent&>(event);

		// Updating the active window
		mpActiveWindow = mpRootWindow->checkWindowForCollisions(castEvent.getPosition());

		// Updating previously highlighted element first
		if (mHighlightedElement)
		{
			if (mHighlightedElement->checkCollision(castEvent.getPosition()))
			{
				// Collision detected! Continue highlight
				mHighlightedElement->setHighlighted(true);
			}
			else
			{
				// Unhighlighting the previously highlighted event
				mHighlightedElement->setHighlighted(false);
				mHighlightedElement = nullptr;
			}
		}

		// Trying to find a selected element
		UIElement* selectedElement = checkForElementCollision(castEvent.getPosition());

		// Deselecting the old highlighted element (if applicable)
		if (mHighlightedElement && selectedElement != mHighlightedElement)
			mHighlightedElement->setHighlighted(false);

		// Highlighting the selected element (if it exists)
		if (selectedElement)
		{

			mHighlightedElement = selectedElement;
			selectedElement->setHighlighted(true);
		}

		// Checking if there is an element currently being clicked
		if (mClickedElement)
		{
			mClickedElement->onHold(castEvent.getClickData());
		}
	}
	else if (event.getType() == EVENT_MOUSE_DOWN)
	{
		// Casting the event
		MouseDownEvent castEvent = static_cast<const MouseDownEvent&>(event);

		// Checking for a collided element
		UIElement* selectedElement = checkForElementCollision(castEvent.getPosition());
		if (selectedElement)
		{
			// If there is an open text entry, close it
			if (mActiveTextInput)
			{
				mActiveTextInput->endTyping(false);
				mActiveTextInput = nullptr;
			}

			// Collision detected!
			mClickedElement = selectedElement;
			selectedElement->setClicked(true);
			selectedElement->onClick(castEvent.getClickData());
		}
	}
	else if (event.getType() == EVENT_MOUSE_UP)
	{
		// Casting the event
		MouseUpEvent castEvent = static_cast<const MouseUpEvent&>(event);

		// Checking if there is an element to release
		if (mClickedElement)
		{
			// Unclicking the element
			mClickedElement->onRelease(castEvent.getClickData());

			// Checking if the release event happened to have deleted the click element
			if (!mClickedElement)
				return;

			// Resetting the clicked elements boolean
			mClickedElement->setClicked(false);

			// Checking if the element has now started a text entry
			TextInput* textInput = mClickedElement->getTextInput();
			if (textInput && textInput->getTyping())
			{
				// Closing out old text input (if necessary)
				if (mActiveTextInput)
					mActiveTextInput->endTyping(false);

				// Setting new text input
				mActiveTextInput = textInput;
			}

			// Setting clicked element to null
			mClickedElement = nullptr;
		}
	}

	else if (event.getType() == EVENT_TEXT_INPUT)
	{
		// Casting the event
		TextInputEvent castEvent = static_cast<const TextInputEvent&>(event);

		// Checking if there is an active text input
		if (mActiveTextInput)
		{
			// If the text input is no longer typing, close it
			if (!(mActiveTextInput->getTyping()))
			{
				mActiveTextInput->endTyping(false);
				mActiveTextInput = nullptr;
			}

			// Otherwise, pass in the keyboard input
			mActiveTextInput->inputText(castEvent.getText());
		}
	}
	else if (event.getType() == EVENT_KEY_DOWN)
	{
		// Casting the event
		KeyDownEvent castEvent = static_cast<const KeyDownEvent&>(event);

		//std::cout << "Key: " << castEvent.getKeyData().mKeycode << std::endl;

		// Checking if there is an active text input
		if (mActiveTextInput)
		{
			// Modifying text input depending on the keycode
			switch (castEvent.getKeyData().mKeycode)
			{
			case 40: // enter key
				mActiveTextInput->endTyping(true);
				break;

			case 41: // escape key
				mActiveTextInput->endTyping(false);
				break;

			case 42: // backspace key
				mActiveTextInput->remove();
				break;

			case 76: // delete key
				mActiveTextInput->remove();
				break;

			case 79: // right arrow key
				mActiveTextInput->resetSelection();
				mActiveTextInput->shiftCursor(1);
				break;

			case 80: // left arrow key
				mActiveTextInput->resetSelection();
				mActiveTextInput->shiftCursor(-1);
				break;

			case 335: // shift + right arrow key
				mActiveTextInput->updateSelection();
				mActiveTextInput->shiftCursor(1);
				break;

			case 336: // shift + left arrow key
				mActiveTextInput->updateSelection();
				mActiveTextInput->shiftCursor(-1);
				break;
			}
		}
	}
}