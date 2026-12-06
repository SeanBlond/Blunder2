#include "Material.h"

// Constructor & Deconstructor definitions
Material::~Material()
{
    // Deallocating all uniforms
    for (Uniform* uniform : mpUniforms)
    {
        delete uniform;
        uniform = nullptr;
    }
    mpUniforms.clear();
}

// Shadercode filepath functions
/*void Material::loadShadercodeFile()
{
	// If the code filepath can't be opened, create a new one
	std::filesystem::path tempPath(mCodeFilepath);
	if (std::filesystem::exists(tempPath))
	{
		// Shadercode file exists, return out!
		return;
	}


	// Defining a propper filepath
	std::string outputFilepath = (mCodeFilepath == "") ? ("resources/Materials/Shaders/" + mMaterialName + ".hlsl") : mCodeFilepath;

	// Shadercode file doesn't exist, start creating a new one
	std::cout << "Shadercode Filepath \"" << mCodeFilepath << "\" does not exist, creating a new one at " << outputFilepath << std::endl;
	mCodeFilepath = outputFilepath;

	// Creating the ostream file
	std::ofstream shadercodeFile(outputFilepath);

	// Outputting the blurb for the material name and available uniforms
	shadercodeFile << "// Shadercode for Material: " << mMaterialName << std::endl;
	shadercodeFile << R"(
// Input Struct contains:
// float3 input.Position, world position of the object
// float2 input.TexCoord, texture coordinate of the object
)" << std::endl;
	shadercodeFile << "// Available Uniforms:" << std::endl;
	for (Uniform* uniform : mpUniforms)
	{
		shadercodeFile << "// " << UniformTypeToString(uniform->getType()) << ' ' << uniform->getUniformName() << ";\n";
	}
	shadercodeFile << std::endl;

	shadercodeFile << "// Main Function" << std::endl <<
		"float4 mainColor(Input input) \n{\n    return float4(1.0, 1.0, 1.0, 1.0);\n};" << std::endl;
}*/

// Uniforms Management function definitions
void Material::addUniform(Uniform* uniform)
{
	// If the material already has the max amount of uniforms, delete the uniform and do nothing
	if (mpUniforms.size() >= MAX_UNIFORM_AMOUNT)
	{
		delete uniform;
		uniform = nullptr;
		return;
	}

    mpUniforms.push_back(uniform);
}
void Material::addBlankUniform()
{
	// Adding a blank float uniform with name "New_Float"
	addUniform(new FloatUniform("_New_Float", 0.0f));

	// Calling function to manage names
	manageUniformNames();
}
void Material::removeUniformAt(const int& index)
{
	// If index is invalid, return out
	if (index < 0 || index >= mpUniforms.size())
		return;

	// Otherwise, remove the uniform!
	mpUniforms.erase(mpUniforms.begin() + index);
}
void Material::replaceUniformAt(const UniformType& newType, const int& index)
{
	// Do nothing if invalid index
	if (index < 0 || index >= mpUniforms.size())
		return;

	// Removing the old one
	std::string uniformName = mpUniforms[index]->getUniformName();
	mpUniforms.erase(mpUniforms.begin() + index);

	// Adding the new uniform
    mpUniforms.insert(mpUniforms.begin() + index, newUniformFromType(newType, uniformName));
}
int Material::getUniformCount() const
{
    return mpUniforms.size();
}
Uniform* Material::getUniformAtIndex(const int& index)
{
    // Returning null if index is out of range
    if (index < 0 || index >= mpUniforms.size())
        return nullptr;

    return mpUniforms[index];
}
void Material::manageUniformNames()
{
	// Defining a set that will contain all uniform names
	std::unordered_set<std::string> usedUniformNames;

	// Loop through all uniforms and add it's name to a 
	for (Uniform* uniform : mpUniforms)
	{
		// Checking if the uniform is equivalent to one already used
		if (usedUniformNames.count(uniform->getUniformName()))
		{
			std::string invalidName = uniform->getUniformName();

			// Equivalent uniform name already taken, adding a footer to it's name then adding it
			for (int i = 0; i < MAX_UNIFORM_AMOUNT + 1; i++)
			{
				// Defining a new name with a number-based footer
				std::string newName = invalidName + '_' + std::to_string(i);

				// If this name is not used, change and add it, then break out of the for loop
				if (!(usedUniformNames.count(newName)))
				{
					uniform->setName(newName);
					usedUniformNames.insert(uniform->getUniformName());
					break;
				}
			}
		}
		else
		{
			// Uniform equivalent not used, add it to the set
			usedUniformNames.insert(uniform->getUniformName());
		}
	}
}

// Saving function defintiion
void Material::saveMaterialToFile()
{
	// Creating the output file
	std::ofstream outputFile(mMaterialFilepath);

	// Checking if the output file is valid
	if (!outputFile)
	{
		std::cout << "Could not save material \"" << mMaterialName << "\" to file \"" << mMaterialFilepath << '\"' << std::endl;
		return;
	}

	// Otherwise, start outputting material info
	outputFile << "MATERIAL " << mMaterialName << std::endl;
	outputFile << "SHADERKEY " << mShaderKey << std::endl;

	// Looping through each uniform and outputting it
	for (Uniform* uniform : mpUniforms)
	{
		outputFile << "UNIFORM " << uniform->getUniformSaveCode() << std::endl;
	}
}