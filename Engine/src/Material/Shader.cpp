#include "Shader.h"

std::string Shader::getShadercode(const std::string& filepath) const
{
	// Loading in the shader code file
	std::string file = filepath + mShaderFilename;
	std::ifstream userShaderFile(file);

	// Checking if the shader file properly loaded, returning null if not
	if (!userShaderFile)
	{
		std::cout << "Failed to load user shader code found at path: " << file << std::endl;
		return "";
	}

	// Outputting all the text within the file
	std::ostringstream stream;
	stream << userShaderFile.rdbuf();
	return stream.str();
}
/*std::string Shader::getFilename() const
{
	std::filesystem::path tempPath(mShaderFilename);
	return (std::filesystem::exists(tempPath) ? tempPath.filename().string() : "");
}*/
bool Shader::getFileExists() const
{
	std::filesystem::path tempPath(mShaderFilename);
	return std::filesystem::exists(tempPath);
}