#include "MaterialWindow.h"

// Functions for generating UI
void MaterialWindow::changeMaterial(MaterialWrapper* material)
{
    // Checking if the material is the same as the old one
    if (material == mpMaterial)
        return; // Do nothing!

    // Setting the new material
    mpMaterial = material;

    // Updating the UI Elements
    createMaterialElements();
}
void MaterialWindow::createMaterialElements()
{
    // Removing all the old elements
    removeAllElements();

    // Updating editting bool
    mIsEditing = false;

    // Checking if the material is null
    if (!mpMaterial)
        return; // Do nothing!

    // Making Renderer & UI scale more accessible
    GraphicsRenderer* renderer = GraphicsDevice::getInstance()->getRenderer();
    float uiScale = renderer->getUIScale();

    // Determining the starting y position of the elements
    float yPos = 5 * uiScale + mPosition.getYOffset();

    // Adding a button for settings
    UIElement* settingsButton = new ImageButton(UIQuad(
        smath::vec2(mPosition.getXOffset() + mPosition.getWidth() - uiScale * 45, yPos + uiScale * 5),
        smath::vec2(uiScale * 30)), 
        "Settings_Symbol", new Event(EVENT_SOFTWARE_TOGGLE_MATERIAL_EDITING));
    addElement(settingsButton);
    yPos += uiScale * 45;

    // Looping through each uniform in the material and adding it
    std::vector<Uniform*> uniformVector = mpMaterial->getMaterial()->getUniformVector();
    for (Uniform* uniform : uniformVector)
    {
        // If the uniform is null, skip
        if (!uniform)
            continue;

        // Otherwise, create a UI element for the uniform
        UIElement* createdElement = createElementFromUniform(uniform);

        // If the element is null, continue past it
        if (!createdElement)
            continue;

        // Otherwise, add it to the vector and set it's position!
        addElement(createdElement);
        createdElement->setQuad(UIQuad(
            smath::vec2(mPosition.getXOffset() + 10 * uiScale, yPos),
            smath::vec2(mPosition.getWidth() - 20 * uiScale, 40 * uiScale)
        ));
        yPos += createdElement->getQuad().h + uiScale * 5;
    }

    // Adding a button for recompiling the material
    UIElement* recompileButton = new TextButton(UIQuad(
        smath::vec2(mPosition.getXOffset() + 10 * uiScale, yPos),
        smath::vec2(mPosition.getWidth() - 20 * uiScale, 40 * uiScale)),
        "Recompile", new Event(EVENT_SOFTWARE_RECOMPILE_MATERIAL), renderer->getTextSize(TEXT_NORMAL)
    );
    addElement(recompileButton);
    yPos += recompileButton->getQuad().h + uiScale * 5;
}
void MaterialWindow::createMaterialSettings()
{
    // Removing all the old elements
    removeAllElements();
    mpShaderDropdown = nullptr;

    // Updating editting bool
    mIsEditing = true;

    // Clearing the uniform type vector
    for (int* type : mpUniformTypes)
    {
        delete type;
        type = nullptr;
    }
    mpUniformTypes.clear();

    // Checking if the material is null
    if (!mpMaterial)
        return; // Do nothing!

    // Making Renderer & UI scale more accessible
    GraphicsRenderer* renderer = GraphicsDevice::getInstance()->getRenderer();
    float uiScale = renderer->getUIScale();

    // Determining the starting y position of the elements
    float yPos = 5 * uiScale + mPosition.getYOffset();

    // Adding a button for settings
    UIElement* settingsButton = new ImageButton(UIQuad(
        smath::vec2(mPosition.getXOffset() + mPosition.getWidth() - uiScale * 45, yPos + uiScale * 5),
        smath::vec2(uiScale * 30)),
        "Settings_Symbol", new Event(EVENT_SOFTWARE_TOGGLE_MATERIAL_EDITING));
    addElement(settingsButton);

    // Adding a text entry for the name
    UIElement* nameTextEntry = new LabelledTextEntry(UIQuad(
        smath::vec2(mPosition.getXOffset() + uiScale * 10, yPos),
        smath::vec2(mPosition.getWidth() - 70 * uiScale, 40 * uiScale)),
        "Name", mpMaterial->getMaterial()->getNameAddress(),
        new Event(EVENT_SOFTWARE_UPDATE_RESOURCE_NAMES)
    );
    addElement(nameTextEntry);
    yPos += nameTextEntry->getQuad().h + uiScale * 5;

    // Adding a shader dropdown for the shadercode
    mpShaderDropdown = new ShaderDropdown(UIQuad(
        smath::vec2(mPosition.getXOffset() + uiScale * 10, yPos),
        smath::vec2(mPosition.getWidth() - 70 * uiScale, 40 * uiScale)),
        mpMaterial->getMaterial()
    );
    addElement(mpShaderDropdown);

    // Adding a button to create a shader file specifically for the current material
    UIElement* createShaderButton = new ImageButton(UIQuad(
        smath::vec2(mPosition.getXOffset() + mPosition.getWidth() - uiScale * 50, yPos),
        smath::vec2(uiScale * 40)),
        "Add_Symbol", new Event(EVENT_SOFTWARE_CREATE_ACTIVE_MATERIAL_SHADERCODE)
    );
    addElement(createShaderButton);
    yPos += mpShaderDropdown->getQuad().h + uiScale * 5;

    // Updating the uniform vector
    mpUniforms = mpMaterial->getMaterial()->getUniformVector();

    // Looping through each uniform in the material and creating settings for it
    for (int i = 0; i < mpUniforms.size(); i++)
    {
        // Adding a integer value for the uniform type
        mpUniformTypes.push_back(new int(mpUniforms[i]->getType()));

        // If the uniform is null, skip
        if (!mpUniforms[i])
            continue;

        // Otherwise, create settings elements for it
        createSettingsFromUniform(mpUniforms[i], i, uiScale, yPos);
    }

    // Adding a button for adding a new uniform
    UIElement* addUniformButton = new TextButton(UIQuad(
        smath::vec2(mPosition.getXOffset() + 10 * uiScale, yPos),
        smath::vec2(mPosition.getWidth() - 20 * uiScale, 40 * uiScale)),
        "Add Uniform", new Event(EVENT_SOFTWARE_ADD_UNIFORM), renderer->getTextSize(TEXT_NORMAL)
    );
    addElement(addUniformButton);
    yPos += addUniformButton->getQuad().h + uiScale * 5;
}
void MaterialWindow::updateElementPositions()
{
    // If there are no elements, exit out
    if (mpElements.size() == 0)
        return;

    // Making Renderer & UI scale more accessible
    GraphicsRenderer* renderer = GraphicsDevice::getInstance()->getRenderer();
    float uiScale = renderer->getUIScale();

    // Determining the starting y position of the elements
    float yPos = 5 * uiScale + mPosition.getYOffset();

    // CHanging how elements are resized based on editing
    if (mIsEditing)
    {
        // Resizing the button for settings
        mpElements[0]->setQuad(UIQuad(
            smath::vec2(mPosition.getXOffset() + mPosition.getWidth() - uiScale * 45, yPos + uiScale * 5),
            smath::vec2(uiScale * 30)
        ));

        // Resizing the text entry for the name
        mpElements[1]->setQuad(UIQuad(
            smath::vec2(mPosition.getXOffset() + uiScale * 10, yPos),
            smath::vec2(mPosition.getWidth() - 70 * uiScale, 40 * uiScale)
        ));

        yPos += mpElements[1]->getQuad().h + uiScale * 5;

        // Resizing the shader dropdown for the shadercode
        mpElements[2]->setQuad(UIQuad(
            smath::vec2(mPosition.getXOffset() + uiScale * 10, yPos),
            smath::vec2(mPosition.getWidth() - 70 * uiScale, 40 * uiScale)
        ));

        // Resizing the button to create a shader file specifically for the current material
        mpElements[3]->setQuad(UIQuad(
            smath::vec2(mPosition.getXOffset() + mPosition.getWidth() - uiScale * 50, yPos),
            smath::vec2(uiScale * 40)
        ));
        yPos += mpElements[2]->getQuad().h + uiScale * 5;

        // Looping through each uniform element
        float elementWidth = (mPosition.getWidth() - uiScale * (25 + 45)) * 0.5f;
        for (int i = 4; i < mpElements.size() - 3; i += 3)
        {
            // Resizing the text entry for the uniform name
            mpElements[i]->setQuad(UIQuad(
                smath::vec2(mPosition.getXOffset() + uiScale * 10, yPos),
                smath::vec2(elementWidth, 40 * uiScale)
            ));

            // Resizing the dropdown for the uniform type
            mpElements[i + 1]->setQuad(UIQuad(
                smath::vec2(mPosition.getXOffset() + uiScale * 15 + elementWidth, yPos),
                smath::vec2(elementWidth, 40 * uiScale)
            ));

            // Resizing the uniform delete button
            mpElements[i + 2]->setQuad(UIQuad(
                smath::vec2(mPosition.getXOffset() + mPosition.getWidth() - 50 * uiScale, yPos),
                smath::vec2(40 * uiScale)
            ));

            yPos += mpElements[i]->getQuad().h + uiScale * 5;
        }

        // Resizing the uniform add button
        mpElements[mpElements.size() - 1]->setQuad(UIQuad(
                smath::vec2(mPosition.getXOffset() + 10 * uiScale, yPos),
                smath::vec2(mPosition.getWidth() - 20 * uiScale, 40 * uiScale)
        ));
    }
    else
    {
        // Resizing the button for settings
        mpElements[0]->setQuad(UIQuad(
            smath::vec2(mPosition.getXOffset() + mPosition.getWidth() - uiScale * 45, yPos + uiScale * 5),
            smath::vec2(uiScale * 30)
        ));
        yPos += mpElements[0]->getQuad().h + uiScale * 10;

        // Looping through each element and updating its quad & interactable
        for (int i = 1; i < mpElements.size() - 1; i++)
        {
            mpElements[i]->setQuad(UIQuad(
                smath::vec2(mPosition.getXOffset() + 10 * uiScale, yPos),
                smath::vec2(mPosition.getWidth() - 20 * uiScale, 40 * uiScale)
            ));
            yPos += mpElements[i]->getQuad().h + uiScale * 5;
        }

        // Resizing the recompilation button
        mpElements[mpElements.size() - 1]->setQuad(UIQuad(
            smath::vec2(mPosition.getXOffset() + 10 * uiScale, yPos),
            smath::vec2(mPosition.getWidth() - 20 * uiScale, 40 * uiScale)
        ));
    }
}
UIElement* MaterialWindow::createElementFromUniform(Uniform* uniform)
{
    // If the uniform is null, return null
    if (!uniform)
        return nullptr;

    // Defining the UI element base
    UIElement* outputElement = nullptr;

    // Allocating & creating the element based on the type
    switch (uniform->getType())
    {
    case UNIFORM_INT:
        outputElement = new IntEntry(UIQuad(), uniform->getUniformName(), static_cast<int*>(uniform->getData()));
        break;
    case UNIFORM_FLOAT:
        outputElement = new FloatEntry(UIQuad(), uniform->getUniformName(), static_cast<float*>(uniform->getData()));
        break;
    case UNIFORM_FLOAT2:
        outputElement = new Float2Entry(UIQuad(), uniform->getUniformName(), static_cast<smath::vec2*>(uniform->getData()));
        break;
    case UNIFORM_FLOAT3:
        outputElement = new Float3Entry(UIQuad(), uniform->getUniformName(), static_cast<smath::vec3*>(uniform->getData()));
        break;
    case UNIFORM_FLOAT4:
        outputElement = new Float4Entry(UIQuad(), uniform->getUniformName(), static_cast<smath::vec4*>(uniform->getData()));
        break;
    }

    // Returning the (potentially) newly created elements
    return outputElement;
}
void MaterialWindow::createSettingsFromUniform(Uniform* uniform, int index, float uiScale, float& yPos)
{
    // Calculating the width of each ui element
    float elementWidth = (mPosition.getWidth() - uiScale * (25 + 45)) * 0.5f;

    // Creating a text entry for the uniform name
    UIElement* uniformNameEntry = new UniformTextEntry(UIQuad(
        smath::vec2(mPosition.getXOffset() + uiScale * 10, yPos),
        smath::vec2(elementWidth, 40 * uiScale)),
        uniform);
    addElement(uniformNameEntry);

    // Creating a dropdown for the uniform type
    UIElement* uniformTypeDropdown = new Dropdown(UIQuad(
        smath::vec2(mPosition.getXOffset() + uiScale * 15 + elementWidth, yPos),
        smath::vec2(elementWidth, 40 * uiScale)),
        mpUniformTypes[index], UNIFORM_OPTIONS, new IntValueEvent(EVENT_SOFTWARE_UPDATE_UNIFORM_TYPE, index));
    addElement(uniformTypeDropdown);

    // Creating a uniform delete button
    UIElement* uniformDeleteButton = new ImageButton(UIQuad(
        smath::vec2(mPosition.getXOffset() + mPosition.getWidth() - 50 * uiScale, yPos),
        smath::vec2(40 * uiScale)),
        "Trash_Symbol", new IntValueEvent(EVENT_SOFTWARE_REMOVE_UNIFORM, index));
    addElement(uniformDeleteButton);

    yPos += uniformNameEntry->getQuad().h + uiScale * 5;
}
void MaterialWindow::updateShaderDropdown()
{
    // Calling the store name function of the dropdown (if it exists)
    if (mpShaderDropdown)
        mpShaderDropdown->storeShaderName();
}

// Override functions (UIWindow)
void MaterialWindow::OpenWindow()
{
    // Creating UI for the material (should there be one)
    createMaterialElements();
}
void MaterialWindow::CloseWindow()
{

}
void MaterialWindow::ResizeWindow()
{
    // Resizing the elements
    updateElementPositions();
}
void MaterialWindow::DrawWindow(GraphicsRenderer* renderer)
{
    // Setting the viewport
    renderer->setNewViewport(mPosition.getRect());

    // Drawing the background 
    renderer->addRectangle(mPosition.getRect(), 0.0f, smath::Color(0.25f));

    // Drawing a background to the elements
    renderer->addRectangle(
        {
            renderer->getUIScale() * 5 + mPosition.getXOffset(), renderer->getUIScale() * 5 + mPosition.getYOffset(),
            mPosition.getWidth() - (renderer->getUIScale() * 10), mPosition.getHeight() - (renderer->getUIScale() * 10)
        },
        0.01f, smath::Color(0.2f)
    );

    // If not editing, draw name of the material
    if (!mIsEditing && mpMaterial)
    {
        renderer->addText(
            mpMaterial->getMaterial()->getName(),
            mPosition.getOffset() + smath::vec2(renderer->getUIScale() * 15, renderer->getUIScale() * 10), 0.04f, renderer->getTextSize(TEXT_NORMAL),
            smath::Color(1), TEXT_H_LEFT, TEXT_V_TOP
        );
    }

    // Looping through each element and drawing it
    for (UIElement* element : mpElements)
    {
        element->drawElement(renderer, 0.05f);
    }
}

// Override function definition (EventListener)
void MaterialWindow::handleEvent(const Event& event)
{
    // Checking if proper event was received
    if (event.getType() == EVENT_SOFTWARE_TOGGLE_MATERIAL_EDITING)
    {
        // If currently editing, delete edditing elements and spawn in new ones
        if (mIsEditing)
        {
            createMaterialElements();
            mIsEditing = false;
        }
        // Otherwise, spawn in settings elements
        else
        {
            createMaterialSettings();
            mIsEditing = true;
        }
    }
    else if (event.getType() == EVENT_SOFTWARE_UPDATE_UNIFORM_TYPE)
    {
        // Casting the event to the propper type
        const IntValueEvent& castEvent = static_cast<const IntValueEvent&>(event);

        // Determing the new value type of the uniform
        UniformType newType = (UniformType)(*mpUniformTypes[castEvent.getIntValue()]);

        // If the material is valid, replace the uniform with a new type
        if (mpMaterial)
        {
            // Checking if the new uniform type is the same as the previous
            if (newType == mpUniforms[castEvent.getIntValue()]->getType())
                return; // Does nothing

            // Replacing the uniform
            mpMaterial->getMaterial()->replaceUniform(newType, mpUniforms[castEvent.getIntValue()]->getUniformName());

            // Recompilig the material
            mpMaterial->generateGraphicsPipeline();

            // Then re-create the UI so the uniform points towards the new uniform
            createMaterialSettings();
        }
    }
    else if (event.getType() == EVENT_SOFTWARE_REMOVE_UNIFORM)
    {
        // Casting the event to the propper type
        const IntValueEvent& castEvent = static_cast<const IntValueEvent&>(event);

        // If the material is valid, remove the uniform of the event index
        if (mpMaterial)
        {
            // Removing the uniform
            mpMaterial->getMaterial()->removeUniform(mpUniforms[castEvent.getIntValue()]->getUniformName());

            // Recreating settings UI
            createMaterialSettings();

            // Recompiling the shader
            mpMaterial->generateGraphicsPipeline();
        }
    }
    else if (event.getType() == EVENT_SOFTWARE_ADD_UNIFORM)
    {
        // Checking if the material is valid
        if (mpMaterial)
        {
            // Adding a basic uniform
            mpMaterial->getMaterial()->addBlankUniform();

            // Recreating settings UI
            createMaterialSettings();

            // Recompiling the shader
            mpMaterial->generateGraphicsPipeline();
        }
    }
    else if (event.getType() == EVENT_SOFTWARE_RECOMPILE_MATERIAL)
    {
        // If there is an active material, recompile it!
        if (mpMaterial)
            mpMaterial->generateGraphicsPipeline();
    }
    else if (event.getType() == EVENT_SOFTWARE_MANAGE_UNIFORM_NAMES)
    {
        // If there is an active material, call the manage names function
        if (mpMaterial)
            mpMaterial->getMaterial()->manageUniformNames();
    }
}

// Private function for adding events to listen to
void MaterialWindow::addEvents()
{
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_TOGGLE_MATERIAL_EDITING, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_UPDATE_UNIFORM_TYPE, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_REMOVE_UNIFORM, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_ADD_UNIFORM, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_RECOMPILE_MATERIAL, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_MANAGE_UNIFORM_NAMES, this);
    EventSystem::getInstance()->addListener(EVENT_SOFTWARE_CREATE_ACTIVE_MATERIAL_SHADERCODE, this);
}