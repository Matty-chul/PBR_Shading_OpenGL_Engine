#include <core/shaders.h>
#include <filesystem>

namespace fs = std::filesystem;

shaderProgram::shaderProgram() {
	name = "";
	program = 0;
}

shaderProgram::shaderProgram(std::string objName) {
	name = objName;
	program = 0;
}

std::string shaderProgram::readShaderFromFile(const std::string filename) {
	std::string shaderContent;
	std::string shaderPath = SHADER_PATH_ROOT + filename;

	std::ifstream shaderFile;
	shaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	std::stringstream  shaderFileStream;

	try {
		shaderFile.open(shaderPath);
		shaderFileStream << shaderFile.rdbuf();
		shaderFile.close();
		shaderContent = shaderFileStream.str();
		return shaderContent;
	}
	catch (std::ifstream::failure e)
	{
		std::cerr << "ERROR::SHADER::COULD NOT READ FILE AT " << shaderPath << std::endl;
		return "";
	}

}


void shaderProgram::createShaders(const std::string vertexShaderName, const std::string fragmentShaderName, const std::string geometryShaderName) {
	
	std::map <int, int> shaderTypes = {
		{0,GL_VERTEX_SHADER},
		{1, GL_FRAGMENT_SHADER},
		{2, GL_GEOMETRY_SHADER}
	};

	std::map <int, std::string> shaderNames = {
		{0, vertexShaderName},
		{1, fragmentShaderName},
		{2, geometryShaderName}
	};

	int totalShaders = 2;
	if (geometryShaderName != "")
		totalShaders += 1;

	for (int choice = 0; choice < totalShaders; choice++) {
		fs::path shaderFilePath = SHADER_PATH_ROOT + shaderNames[choice];
		if (!fs::exists(shaderFilePath)) {
			std::cerr << "Error reading " << shaderNames[choice] << " content. Switching to default shaders...\n";
			shaderNames[0] = "Default.VS.glsl";
			shaderNames[1] = "Default.FS.glsl";
			totalShaders = 2;
			break;
		}
		 
	}

	program = glCreateProgram();
	

	for (int choice = 0; choice < totalShaders; choice++) {
		
		int shader = glCreateShader(shaderTypes[choice]);

		std::string shaderContent = readShaderFromFile(shaderNames[choice]);
		const char* convertedShaderContent = shaderContent.c_str();

		glShaderSource(shader, 1, &convertedShaderContent, NULL);
		glCompileShader(shader);

		bool isShaderOk = shaderUtils::checkShaderCompileStatus(shader);
		if (!isShaderOk) return;
		

		glAttachShader(program, shader);
		glDeleteShader(shader);
	}

	glLinkProgram(program);
	shaderUtils::checkProgramLinkStatus(program);
	

}

void shaderProgram::use() {
	glUseProgram(this->program);
}

bool shaderUtils::checkShaderCompileStatus(int shader) {
	int success;
	char infoLog[512];
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(shader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
		return false;
	}
	return true;
}

bool shaderUtils::checkProgramLinkStatus(int program) {
	int success;
	char infoLog[512];
	glGetProgramiv(program, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(program, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
		return false;
	}
	return true;
}