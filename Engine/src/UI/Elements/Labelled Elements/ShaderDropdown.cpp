#include "ShaderDropdown.h"
#include "../../../ResourceManagement/ResourceManager.h"

// Override functions
void ShaderDropdown::generateInteractable()
{
    // Delete the old interactable
    delete mpInteractable;

    // Defining interactaqble quad
    mInteractableQuad = UIQuad(
        mQuad.x + mQuad.w * 0.3f,
        mQuad.y,
        mQuad.w * 0.7f,
        mQuad.h
    );

    // Creating new interactable
    mpInteractable = new QuadInteractable(mInteractableQuad.getSDL_FRect());
}

void ShaderDropdown::onClick(MouseClickData clickData)
{
    // Clearing the options list (just in case it isn't already)
    mShaderOptions.clear();

    // Attempting to get a pointer to the Shader Managers
    ShaderManager* manager = ResourceManager::getInstance()->getShaderManager();
    if (!manager) { return; } // No manager, return out

    // Generating the shader options
    mShaderOptions.push_back({ 0, "No Shader" });
    for (auto shaderOption : *(manager->getShadersMap()))
    {
        mShaderOptions.push_back({
            shaderOption.first,
            shaderOption.second->getShaderFilename()
            });
    }

    // Activating dropdown
    mDroppedDown = true;

    // Clamping value to bhe within the options range
    mIndex = smath::clamp(mIndex, 0, (int)mShaderOptions.size());
}
void ShaderDropdown::onHold(MouseClickData clickData)
{
    float lowestPoint = mQuad.y + mQuad.h + (mQuad.h * mShaderOptions.size());
    bool directionDown = (lowestPoint < GraphicsDevice::getInstance()->getDisplayHeight());

    // Checking each options for a mouse y-collision
    for (int i = 0; i < mShaderOptions.size(); i++)
    {
        // Getting the y positions to check
        float optionHeight = mQuad.h;
        float firstOptionYPos = mQuad.y + optionHeight;
        smath::vec2 optionCorners;

        if (directionDown)
        {
            optionCorners = smath::vec2(
                mQuad.y + mQuad.h,
                mQuad.y + (mQuad.h * (i + 2))
            );
        }
        else
        {
            optionCorners = smath::vec2(
                mQuad.y - (mQuad.h * (i + 1)),
                mQuad.y
            );
        }

        // Checking collision
        if (clickData.mPosition.y >= optionCorners.x && clickData.mPosition.y <= optionCorners.y)
        {
            mIndex = i;
            break;
        }
    }
}
void ShaderDropdown::onRelease(MouseClickData clickData)
{
    // Deactivating dropdown
    mDroppedDown = false;

    // Updating the gameobject shader based on the selected option
    if (mpMaterial)
    {
        mpMaterial->setShaderKey(mShaderOptions[mIndex].mKey);
    }

    // Storing the newly selected shader name
    storeShaderName();

    // Clearing the options list
    mShaderOptions.clear();

    // Calling click event if needed
    if (mpClickEvent)
        EventSystem::getInstance()->fire(*mpClickEvent);
}
void ShaderDropdown::drawElement(GraphicsRenderer* renderer, float layerOffset)
{
    // Getting the color effetc
    smath::Color effect = 1.0f;
    if (mClicked)
        effect = 0.5f;
    else if (mHighlighted)
        effect = 0.75f;

    // Drawing the label
    renderer->addText(
        "Shader",
        smath::vec2(mInteractableQuad.x - renderer->getUIScale() * 4, mQuad.getCenterY()), layerOffset + 0.01f, renderer->getTextSize(TEXT_NORMAL),
        smath::Color(1), TEXT_H_RIGHT, TEXT_V_MIDDLE);

    // Drawing Dropdown Box
    renderer->addRectangle(mInteractableQuad.getSDL_FRect(), layerOffset, smath::Color(0.15f) * effect);

    // Drawing text for the current value
    renderer->addText(mStoredShaderName, mInteractableQuad.MiddleRight() - smath::vec2(1.0f * renderer->getUIScale(), 0.0f), layerOffset + 0.01f, renderer->getTextSize(TEXT_NORMAL), smath::Color(1.0f), TEXT_H_RIGHT, TEXT_V_MIDDLE);

    // Drawing Dropdown Icon
    std::string dropdownKey = (mDroppedDown ? "Dropdown_True_Symbol" : "Dropdown_False_Symbol");
    renderer->addTexQuad(mInteractableQuad.MiddleLeft() + smath::vec2(8.0f * renderer->getUIScale(), 0.0f), smath::vec2(mInteractableQuad.h * 0.5f), layerOffset + 0.02f, dropdownKey, smath::Color(1), true);

    // Drawing each option if dropped down
    if (mDroppedDown)
    {
        // Storing the old renderer layer 
        RenderLayer oldLayer = renderer->getCurrentLayer();

        // Setting new layer 
        renderer->setActiveLayer(UI_POPUP_LAYER);

        // Setting optionYSize for UI interaction
        float optionWidth = mInteractableQuad.w;

        // Checking if there is enough space for the dropdown to drop downwards
        float lowestPoint = mInteractableQuad.y + mInteractableQuad.h + (mInteractableQuad.h * mShaderOptions.size());
        bool directionDown = (lowestPoint < GraphicsDevice::getInstance()->getDisplayHeight());

        // Drawing a quad that outlines the options
        SDL_FRect outlineCorner =
        {
            mInteractableQuad.x - (renderer->getUIScale() * 5.0f),
            mInteractableQuad.y + (directionDown ? mInteractableQuad.h : -(mInteractableQuad.h * mShaderOptions.size()) - (renderer->getUIScale() * 5.0f)),
            mInteractableQuad.w + (renderer->getUIScale() * 10.0f),
            (mInteractableQuad.h * mShaderOptions.size()) + (renderer->getUIScale() * 5.0f)
        };
        renderer->addRectangle(outlineCorner, 0.0f, smath::Color(0.25f));

        // Drawing each option
        for (int i = 0; i < mShaderOptions.size(); i++)
        {
            float optionYOffset = mInteractableQuad.y + (directionDown ? 1 : -1) * (mInteractableQuad.h * (i + 1));

            // Highlighting the option if it is currently selected
            smath::Color optionColor = (i % 2 == 0 ? smath::Color(0.225f) : smath::Color(0.2f));
            optionColor = (i == mIndex ? smath::Color(0.275f) : optionColor);

            // Drawing Dropdown Box
            renderer->addRectangle(
                {
                    mInteractableQuad.x,
                    optionYOffset,
                    mInteractableQuad.w,
                    mInteractableQuad.h,
                }, 0.01f, optionColor);

            // Drawing Option Circle
            renderer->addCircle(smath::vec2(mInteractableQuad.x + 8.0f * renderer->getUIScale(), optionYOffset + mInteractableQuad.h * 0.5f), 3.0f * renderer->getUIScale(), 0.03f, smath::Color(1), 18);

            // Drawing Value
            renderer->addText(mShaderOptions[i].mName, smath::vec2(mInteractableQuad.x + mInteractableQuad.w, mInteractableQuad.h * 0.5f) + smath::vec2(-1.0f * renderer->getUIScale(), optionYOffset), 0.02f, renderer->getTextSize(TEXT_NORMAL), smath::Color(1.0f), TEXT_H_RIGHT, TEXT_V_MIDDLE);
        }

        // Reverting to old layer 
        renderer->setActiveLayer(oldLayer);
    }
}

// Definitioon for function for generating shader name
void ShaderDropdown::storeShaderName()
{
    // Checking for the material's shader's name
    if (!mpMaterial)
    {
        mStoredShaderName = "Invalid Material";
        return;
    }

    // Attempting to get the specific shader
    Shader* shader = ResourceManager::getInstance()->getShader(mpMaterial->getShaderKey());
    if (!shader)
    {
        mStoredShaderName = "No Shader";
        return;
    }

    // Outputting the shader name (finally)
    mStoredShaderName = shader->getShaderFilename();
}