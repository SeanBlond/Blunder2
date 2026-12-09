#include "Material.h"

// Constructor & Deconstructor definitions
Material::~Material()
{
    // Deallocating all uniforms
    for (auto pair : mpUniformsMap)
    {
        delete pair.second;
		pair.second = nullptr;
    }
    mpUniformsMap.clear();
}

// Uniforms Management function definitions
void Material::addUniform(Uniform* uniform)
{
	// If the uniform is null, return out
	if (!uniform)
		return;

	// If the material already has the max amount of uniforms, delete the uniform and do nothing
	if (mpUniformsMap.size() >= MAX_UNIFORM_AMOUNT)
	{
		delete uniform;
		uniform = nullptr;
		return;
	}

	// Checking if the new uniform has the same name as another
	if (mpUniformsMap.contains(uniform->getUniformName()))
	{
		// Material has the same name as another, convert it to a valid name
		std::cout << "MAP ALREADY CONTAINS " << uniform->getUniformName() << std::endl;
		changeToValidName(uniform);
		std::cout << "NAME CHANGED TO " << uniform->getUniformName() << std::endl;

		delete uniform;
		uniform = nullptr;
		return;
	}

	mpUniformsMap.insert({ uniform->getUniformName(), uniform });
}
void Material::addBlankUniform()
{
	// Adding a blank float uniform with name "New_Float"
	addUniform(new FloatUniform("_New_Float", 0.0f));
}
void Material::removeUniform(const std::string& key)
{
	// Otherwise, remove the uniform!
	mpUniformsMap.erase(key);
}
void Material::replaceUniform(const UniformType& newType, const std::string& key)
{
	// If the map does not contian the key, return out
	if (!(mpUniformsMap.contains(key)))
		return;

	// Removing the old one
	std::string uniformName = mpUniformsMap[key]->getUniformName();
	delete mpUniformsMap[key];
	mpUniformsMap.erase(key);

	// Adding the new uniform
	mpUniformsMap.insert({ uniformName, newUniformFromType(newType, uniformName) });
}
int Material::getUniformCount() const
{
    return mpUniformsMap.size();
}
Uniform* Material::getUniform(const std::string& key)
{
    return mpUniformsMap.at(key);
}
void Material::manageUniformNames()
{
	// Generating a vector of the pairs of the map
	std::vector<std::pair<std::string, Uniform*>> pairVector;
	pairVector.reserve(mpUniformsMap.size());
	for (auto pair : mpUniformsMap)
	{
		pairVector.push_back(pair);
	}

	// Looping through each uniform and checking two things:
	// 1. Is the uniform key the same as the uniform's name?
	// 2. is the uniforms name/key already used in the map?
	for (auto pair : pairVector)
	{
		// If the uniform value of the pair is invalid, remove it and continue on
		if (!(pair.second))
		{
			mpUniformsMap.erase(pair.first);
			continue;
		}

		// Checking if the key and uniform name are the same
		if (pair.first != pair.second->getUniformName())
		{
			// Defining the uniform
			Uniform* uniform = pair.second;

			// First try to resolve any issues with a potential duplicate name
			changeToValidName(uniform);

			// Then erase the entry with the old key, and add in the new
			mpUniformsMap.erase(pair.first);
			mpUniformsMap.insert({ uniform->getUniformName(), uniform });
		}
	}
}

// Saving function defintiion
std::string Material::saveMaterialToFile(const std::string& materialRoot)
{
	// Creating the output file
	std::string matFilepath = materialRoot + mMaterialName + ".mat";
	std::ofstream outputFile(matFilepath);

	// Checking if the output file is valid
	if (!outputFile)
	{
		std::cout << "Could not save material \"" << mMaterialName << "\" to file \"" << matFilepath << '\"' << std::endl;
		return "";
	}

	// Otherwise, start outputting material info
	outputFile << "MATERIAL " << mMaterialName << std::endl;
	outputFile << "SHADERKEY " << mShaderKey << std::endl;

	// Looping through each uniform and outputting it
	for (auto pair : mpUniformsMap)
	{
		outputFile << "UNIFORM " << pair.second->getUniformSaveCode() << std::endl;
	}

	// Returning the filepath
	return matFilepath;
}

// Uniform name change function definition
void Material::changeToValidName(Uniform* uniform)
{
	// If the uniform's name is not already within the map, do nothing
	if (!mpUniformsMap.contains(uniform->getUniformName()))
		return;

	// Otherwise, continuely try to add a footer to it's name that makes it unique
	std::string invalidName = uniform->getUniformName();
	for (int i = 0; i < MAX_UNIFORM_AMOUNT + 1; i++)
	{
		// Defining a new name with a number-based footer
		std::string newName = invalidName + '_' + std::to_string(i);

		// If this name is not used, change and add it, then break out of the for loop
		if (!(mpUniformsMap.contains(newName)) && newName != "_Time")
		{
			uniform->setName(newName);
			break;
		}
	}
}

// Getter definition(s)
std::vector<Uniform*> Material::getUniformVector() const
{
	// Defining the vector
	std::vector<Uniform*> uniformVector;
	uniformVector.reserve(mpUniformsMap.size());

	// Looping through each key pair and adding the second value to the vector
	for (auto pair : mpUniformsMap)
	{
		uniformVector.push_back(pair.second);
	}

	// Returning the vector
	return uniformVector;
}

// Material Uniform Value Setter definitions
void Material::setInt(const std::string& key, const int& value)
{
	// If there is no uniform with the name 'key', return out
	if (!mpUniformsMap.contains(key))
		return;

	// Otherwise, check if the keyed uniform matches the type of the function call
	if (mpUniformsMap[key]->getType() != UNIFORM_INT)
		return; // Mismatch type, return out

	// Otherwise, set the value of the uniform
	IntUniform* castUniform = static_cast<IntUniform*>(mpUniformsMap[key]);
	castUniform->setValue(value);
}
void Material::setFloat(const std::string& key, const float& value)
{
	// If there is no uniform with the name 'key', return out
	if (!mpUniformsMap.contains(key))
		return;

	// Otherwise, check if the keyed uniform matches the type of the function call
	if (mpUniformsMap[key]->getType() != UNIFORM_FLOAT)
		return; // Mismatch type, return out

	// Otherwise, set the value of the uniform
	FloatUniform* castUniform = static_cast<FloatUniform*>(mpUniformsMap[key]);
	castUniform->setValue(value);
}
void Material::setFloat2(const std::string& key, const smath::vec2& value)
{
	// If there is no uniform with the name 'key', return out
	if (!mpUniformsMap.contains(key))
		return;

	// Otherwise, check if the keyed uniform matches the type of the function call
	if (mpUniformsMap[key]->getType() != UNIFORM_FLOAT2)
		return; // Mismatch type, return out

	// Otherwise, set the value of the uniform
	Float2Uniform* castUniform = static_cast<Float2Uniform*>(mpUniformsMap[key]);
	castUniform->setValue(value);
}
void Material::setFloat3(const std::string& key, const smath::vec3& value)
{
	// If there is no uniform with the name 'key', return out
	if (!mpUniformsMap.contains(key))
		return;

	// Otherwise, check if the keyed uniform matches the type of the function call
	if (mpUniformsMap[key]->getType() != UNIFORM_FLOAT3)
		return; // Mismatch type, return out

	// Otherwise, set the value of the uniform
	Float3Uniform* castUniform = static_cast<Float3Uniform*>(mpUniformsMap[key]);
	castUniform->setValue(value);
}
void Material::setFloat4(const std::string& key, const smath::vec4& value)
{
	// If there is no uniform with the name 'key', return out
	if (!mpUniformsMap.contains(key))
		return;

	// Otherwise, check if the keyed uniform matches the type of the function call
	if (mpUniformsMap[key]->getType() != UNIFORM_FLOAT4)
		return; // Mismatch type, return out

	// Otherwise, set the value of the uniform
	Float4Uniform* castUniform = static_cast<Float4Uniform*>(mpUniformsMap[key]);
	castUniform->setValue(value);
}

// Material Uniform Value Getters
int Material::getInt(const std::string& key)
{
	// Checking if the material contains a uniform of that type
	Uniform* uniform = getUniform(key);
	if (!uniform || uniform->getType() != UNIFORM_INT)
		return 0; // Material does not have material of the propper type, return basic value

	// Otherwise, cast the uniforms data to that type and return it
	int data = *(static_cast<int*>(uniform->getData()));
	return data;
}
float Material::getFloat(const std::string& key)
{
	// Checking if the material contains a uniform of that type
	Uniform* uniform = getUniform(key);
	if (!uniform || uniform->getType() != UNIFORM_FLOAT)
		return 0; // Material does not have material of the propper type, return basic value

	// Otherwise, cast the uniforms data to that type and return it
	float data = *(static_cast<float*>(uniform->getData()));
	return data;
}
smath::vec2 Material::getFloat2(const std::string& key)
{
	// Checking if the material contains a uniform of that type
	Uniform* uniform = getUniform(key);
	if (!uniform || uniform->getType() != UNIFORM_FLOAT2)
		return smath::vec2(0); // Material does not have material of the propper type, return basic value

	// Otherwise, cast the uniforms data to that type and return it
	smath::vec2 data = *(static_cast<smath::vec2*>(uniform->getData()));
	return data;
}
smath::vec3 Material::getFloat3(const std::string& key)
{
	// Checking if the material contains a uniform of that type
	Uniform* uniform = getUniform(key);
	if (!uniform || uniform->getType() != UNIFORM_FLOAT3)
		return smath::vec3(0); // Material does not have material of the propper type, return basic value

	// Otherwise, cast the uniforms data to that type and return it
	smath::vec3 data = *(static_cast<smath::vec3*>(uniform->getData()));
	return data;
}
smath::vec4 Material::getFloat4(const std::string& key)
{
	// Checking if the material contains a uniform of that type
	Uniform* uniform = getUniform(key);
	if (!uniform || uniform->getType() != UNIFORM_FLOAT4)
		return smath::vec4(0); // Material does not have material of the propper type, return basic value

	// Otherwise, cast the uniforms data to that type and return it
	smath::vec4 data = *(static_cast<smath::vec4*>(uniform->getData()));
	return data;
}