#include "LockedWindow.h"

// Deconstructor
LockedWindow::~LockedWindow()
{
	// Deleting windows
	for (UIWindow* window : mpWindows)
	{
		delete window;
	}
	mpWindows.clear();

	// Deleting the buttons
	removeAllButtons();

	// Deleting Connected Windows
	delete mpLeftWindow;
	mpLeftWindow = nullptr;
	delete mpRightWindow;
	mpRightWindow = nullptr;
	delete mpTopWindow;
	mpTopWindow = nullptr;
	delete mpBottomWindow;
	mpBottomWindow = nullptr;
}

// Getters
smath::vec2 LockedWindow::getMainWindowDimensions() const
{ 
	//smath::vec2 mainSpacing = smath::vec2(
	//	(mpLeftWindow ? mSpacing : 0.0f) + (mpRightWindow ? mSpacing : 0.0f),
	//	(mpBottomWindow ? mSpacing : 0.0f) + (mpTopWindow ? mSpacing : 0.0f)
	//);
	return (smath::vec2(1) - mPercentageUsed) * mDimensions;
}
float LockedWindow::getXOffset() const
{
	float xOffset = 0.0f;

	// If there is a left window, add its width to the offset
	if (mpLeftWindow)
		xOffset += mLeftWidth * mDimensions.x;

	// If there is a parent, add it's offset to this one
	if (mpParent)
	{
		xOffset += mpParent->getXOffset();

		// If this window is a left child, subtract its width from the parent offset
		if (mChildPosition == POS_LEFT)
			xOffset -= mDimensions.x;

		// If this window is a right child, add the parent window width to the offset
		else if (mChildPosition == POS_RIGHT)
			xOffset += mpParent->getMainWindowDimensions().x;
	}

	return xOffset;
}
float LockedWindow::getYOffset() const
{
	float yOffset = 0.0f;

	// If there is a top window, add its width to the offset
	if (mpTopWindow)
		yOffset += mTopHeight * mDimensions.y;

	// If there is a parent, add it's offset to this one
	if (mpParent)
	{
		yOffset += mpParent->getYOffset();

		// If this window is a top child, subtract its width from the parent offset
		if (mChildPosition == POS_TOP)
			yOffset -= mDimensions.y;

		// If this window is a bottom child, add the parent window width to the offset
		else if (mChildPosition == POS_BOTTOM)
			yOffset += mpParent->getMainWindowDimensions().y;
	}

	return yOffset;
}

// Setters
void LockedWindow::addLeftWindow(UIWindow* window, float width)
{
	// If there is not already a left locked window, create it
	if (!mpLeftWindow)
		this->mpLeftWindow = new LockedWindow(window, this, smath::vec2(0), POS_LEFT, mSpacing);

	// Otherwise, just add the window
	else
		this->mpLeftWindow->addWindow(window);

	// Updating the window dimensions
	mpLeftWindow->setParent(this);
	setLeftWidth(width);

	// Opening the window
	window->OpenWindow();
}
void LockedWindow::addRightWindow(UIWindow* window, float width)
{
	// If there is not already a right locked window, create it
	if (!mpRightWindow)
		this->mpRightWindow = new LockedWindow(window, this, smath::vec2(0), POS_RIGHT, mSpacing);

	// Otherwise, just add the window
	else
		this->mpRightWindow->addWindow(window);

	// Updating the window dimensions
	mpRightWindow->setParent(this);
	setRightWidth(width);

	// Opening the window
	window->OpenWindow();
}
void LockedWindow::addTopWindow(UIWindow* window, float height)
{
	// If there is not already a top locked window, create it
	if (!mpTopWindow)
		this->mpTopWindow = new LockedWindow(window, this, smath::vec2(0), POS_TOP, mSpacing);

	// Otherwise, just add the window
	else
		this->mpTopWindow->addWindow(window);

	// Updating the window dimensions
	mpTopWindow->setParent(this);
	setTopHeight(height);

	// Opening the window
	window->OpenWindow();
}
void LockedWindow::addBottomWindow(UIWindow* window, float height)
{
	// If there is not already a bottom locked window, create it
	if (!mpBottomWindow)
		this->mpBottomWindow = new LockedWindow(window, this, smath::vec2(0), POS_BOTTOM, mSpacing);

	// Otherwise, just add the window
	else
		this->mpBottomWindow->addWindow(window);

	// Updating the window dimensions
	mpBottomWindow->setParent(this);
	setBottomHeight(height);

	// Opening the window
	window->OpenWindow();
}

// Functions
void LockedWindow::UpdateDimensions()
{
	// Calcuting percantage used
	smath::vec2 tempPercentageUsed = smath::vec2(0);
	// X
	if (mpLeftWindow)
		tempPercentageUsed.x += mLeftWidth;
	if (mpRightWindow)
		tempPercentageUsed.x += mRightWidth;
	// Y
	if (mpTopWindow)
		tempPercentageUsed.y += mTopHeight;
	if (mpBottomWindow)
		tempPercentageUsed.y += mBottomHeight;

	mPercentageUsed = tempPercentageUsed;

	// Updating window sizes
	float topBottomWindowWidth = mDimensions.x * (1.0f - mPercentageUsed.x);
	if (mpLeftWindow)
		mpLeftWindow->setDimensions(smath::vec2(mLeftWidth * mDimensions.x, mDimensions.y), mSpacing);
	if (mpRightWindow)
		mpRightWindow->setDimensions(smath::vec2(mRightWidth * mDimensions.x, mDimensions.y), mSpacing);
	if (mpTopWindow)
		mpTopWindow->setDimensions(smath::vec2(topBottomWindowWidth, mTopHeight * mDimensions.y), mSpacing);
	if (mpBottomWindow)
		mpBottomWindow->setDimensions(smath::vec2(topBottomWindowWidth, mBottomHeight * mDimensions.y), mSpacing);

	// Resizing UI Window dimensions
	smath::vec2 mainWindowDimensions = getMainWindowDimensions();
	smath::vec2 windowOffset = getOffset();

	// Adding spacing (if applicable)
	mainWindowDimensions -= smath::vec2(
		(mpLeftWindow ? mSpacing : 0.0f) + (mpRightWindow ? mSpacing : 0.0f),
		(mpTopWindow ? mSpacing : 0.0f) + (mpBottomWindow ? mSpacing : 0.0f)
	);
	windowOffset += smath::vec2(
		(mpLeftWindow ? mSpacing : 0.0f),
		(mpTopWindow ? mSpacing : 0.0f)
	);

	// Defining the button quad
	float buttonQuadHeight = GraphicsDevice::getInstance()->getRenderer()->getTextSize(TEXT_NORMAL) * 1.5f;
	mButtonQuad = UIQuad(
		windowOffset,
		smath::vec2(mainWindowDimensions.x, buttonQuadHeight)
	);

	// Regenerating the buttons
	generateWindowButtons();

	// Modifying the window stuff
	mainWindowDimensions -= smath::vec2(0.0f, buttonQuadHeight);
	windowOffset += smath::vec2(0.0f, buttonQuadHeight);

	// Looping through each window and updating it's position
	for (UIWindow* window : mpWindows)
	{
		window->mPosition.setPosition(mainWindowDimensions, windowOffset);
		window->ResizeWindow();
	}
}
LockedWindow* LockedWindow::checkWindowForCollisions(smath::vec2 position)
{
	// Checking a modified quad that also contains the button quad
	UIQuad checkQuad = UIQuad(
		mButtonQuad.getPosition(), 
		getMainWindowDimensions() + smath::vec2(0.0f, mButtonQuad.h)
	);
	if (checkUICollision(position, checkQuad.getSDL_FRect()))
	{
		return this;
	}

	// Checking connected windows
	if (mpLeftWindow)
	{
		LockedWindow* checkedWindow = mpLeftWindow->checkWindowForCollisions(position);
		if (checkedWindow != nullptr)
			return checkedWindow;
	}
	if (mpRightWindow)
	{
		LockedWindow* checkedWindow = mpRightWindow->checkWindowForCollisions(position);
		if (checkedWindow != nullptr)
			return checkedWindow;
	}
	if (mpTopWindow)
	{
		LockedWindow* checkedWindow = mpTopWindow->checkWindowForCollisions(position);
		if (checkedWindow != nullptr)
			return checkedWindow;
	}
	if (mpBottomWindow)
	{
		LockedWindow* checkedWindow = mpBottomWindow->checkWindowForCollisions(position);
		if (checkedWindow != nullptr)
			return checkedWindow;
	}

	// No Collision Detected
	return nullptr;
}
UIElement* LockedWindow::checkElementsForCollision(smath::vec2 position)
{
	// Checking the window buttons
	for (TextButton* button : mpWindowButtons)
	{
		if (button->getInteractable()->checkCollision(position))
		{
			return button;
		}
	}

	// Checking the active window
	if (getActiveWindow())
	{
		UIElement* potentialElement = getActiveWindow()->getElementAtPos((smath::ivec2)position);
		if (potentialElement)
			return potentialElement;
	}

	// Checking connected windows
	if (mpLeftWindow)
	{
		UIElement* checkedElement = mpLeftWindow->checkElementsForCollision(position);
		if (checkedElement != nullptr)
			return checkedElement;
	}
	if (mpRightWindow)
	{
		UIElement* checkedElement = mpRightWindow->checkElementsForCollision(position);
		if (checkedElement != nullptr)
			return checkedElement;
	}
	if (mpTopWindow)
	{
		UIElement* checkedElement = mpTopWindow->checkElementsForCollision(position);
		if (checkedElement != nullptr)
			return checkedElement;
	}
	if (mpBottomWindow)
	{
		UIElement* checkedElement = mpBottomWindow->checkElementsForCollision(position);
		if (checkedElement != nullptr)
			return checkedElement;
	}

	// Otherwise, return null
	return nullptr;
}
void LockedWindow::DrawWindows(GraphicsRenderer* renderer)
{
	// Drawing the main window
	getActiveWindow()->DrawWindow(renderer);

	// Drawing connected windows
	if (mpLeftWindow)
		mpLeftWindow->DrawWindows(renderer);
	if (mpRightWindow)
		mpRightWindow->DrawWindows(renderer);
	if (mpTopWindow)
		mpTopWindow->DrawWindows(renderer);
	if (mpBottomWindow)
		mpBottomWindow->DrawWindows(renderer);
}
void LockedWindow::DrawWindowButtons(GraphicsRenderer* renderer)
{
	// Drawing the buttons
	for (TextButton* button : mpWindowButtons)
	{
		button->drawElement(renderer, 0.1f);
	}

	// Drawing connected windows
	if (mpLeftWindow)
		mpLeftWindow->DrawWindowButtons(renderer);
	if (mpRightWindow)
		mpRightWindow->DrawWindowButtons(renderer);
	if (mpTopWindow)
		mpTopWindow->DrawWindowButtons(renderer);
	if (mpBottomWindow)
		mpBottomWindow->DrawWindowButtons(renderer);
}

// Window Functions
void LockedWindow::setWindowIndex(uint8_t index)
{
	// Clamping the index to the range
	mWindowIndex = smath::clamp(index, (uint8_t)0, (uint8_t)mpWindows.size());
}
void LockedWindow::addWindow(UIWindow* newWindow)
{
	// If there's already 4 windows, or if the window is null, delete the new window and return
	if (!newWindow || mpWindows.size() >= 4)
	{
		delete newWindow;
		return;
	}

	// Otherwise, add and open it
	mpWindows.push_back(newWindow);
	newWindow->OpenWindow();
	UpdateDimensions();
}
void LockedWindow::removeWindow(uint8_t index)
{
	// Returning out if the index is invalid
	if (index >= mpWindows.size())
		return;

	// Otherwise, close the window, delete, and erase it
	mpWindows[index]->CloseWindow();
	delete mpWindows[index];
	mpWindows.erase(mpWindows.begin() + index);

	// If the active window was removed, reset the index
	if (mWindowIndex == index)
		mWindowIndex = 0;

	// Regenerating buttons
	generateWindowButtons();
}
UIWindow* LockedWindow::getWindow(uint8_t index)
{
	// Returning null if the index is out of range
	if (index >= mpWindows.size())
		return nullptr;

	// Returning the window
	return mpWindows[index];
}
void LockedWindow::generateWindowButtons()
{
	// Removing previous buttons
	removeAllButtons();

	// If there are no windows, return out
	if (mpWindows.size() == 0)
		return;

	// Defining button size
	float buttonSize = mButtonQuad.w / mpWindows.size();

	// Creating a button for each window
	for (int i = 0; i < mpWindows.size(); i++)
	{
		mpWindowButtons.push_back(new TextButton(UIQuad(
			mButtonQuad.getPosition() + smath::vec2(buttonSize * i, 0.0f),
			smath::vec2(buttonSize, mButtonQuad.h)),
			mpWindows[i]->getWindowName(), new IntValueEvent(EVENT_SOFTWARE_CHANGE_WINDOW, i),
			GraphicsDevice::getInstance()->getRenderer()->getTextSize(TEXT_NORMAL)
		));
	}
}
void LockedWindow::removeAllButtons()
{
	for (auto button : mpWindowButtons)
	{
		delete button;
	}
	mpWindowButtons.clear();
}