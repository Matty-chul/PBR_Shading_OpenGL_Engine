#include <core/shaders.h>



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
		return NULL;
	}

}

void shaderProgram::linkShaders(const std::string vertexShaderName, const std::string fragmentShaderName) {
	int vertexShader, fragmentShader;

	int success;
	char infoLog[512];

	//vertex shader
	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	std::string vertexShaderContent = readShaderFromFile(vertexShaderName);

	const char* glVertexShaderContent = vertexShaderContent.c_str(); // NEEDS OPTIMIZATION
	glShaderSource(vertexShader, 1, &glVertexShaderContent, NULL);
	glCompileShader(vertexShader);

	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
		return;
	}

	//fragment shader
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	std::string fragmentShaderContent = readShaderFromFile(fragmentShaderName);
	const char* glFragmentShaderContent = fragmentShaderContent.c_str();
	glShaderSource(fragmentShader, 1, &glFragmentShaderContent, NULL);
	glCompileShader(fragmentShader);

	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
		return;
	}

	ID = glCreateProgram();
	glAttachShader(ID, vertexShader);
	glAttachShader(ID, fragmentShader);
	glLinkProgram(ID);
	// print linking errors if any
	glGetProgramiv(ID, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(ID, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
		return;
	}
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

}

void shaderProgram::linkShaders(const std::string vertexShaderName, const std::string fragmentShaderName, const std::string geometryShaderName) {
	int vertexShader, fragmentShader, geometryShader;

	int success;
	char infoLog[512];

	//vertex shader
	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	std::string vertexShaderContent = readShaderFromFile(vertexShaderName);

	const char* glVertexShaderContent = vertexShaderContent.c_str(); // NEEDS OPTIMIZATION
	glShaderSource(vertexShader, 1, &glVertexShaderContent, NULL);
	glCompileShader(vertexShader);

	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
		return;
	}

	//fragment shader
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	std::string fragmentShaderContent = readShaderFromFile(fragmentShaderName);
	const char* glFragmentShaderContent = fragmentShaderContent.c_str();
	glShaderSource(fragmentShader, 1, &glFragmentShaderContent, NULL);
	glCompileShader(fragmentShader);

	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
		return;
	}


	//geometry shader

	geometryShader = glCreateShader(GL_GEOMETRY_SHADER);
	std::string geometryShaderContent = readShaderFromFile(geometryShaderName);
	const char* glGeometryShaderContent = geometryShaderContent.c_str();
	glShaderSource(geometryShader, 1, &glGeometryShaderContent, NULL);
	glCompileShader(geometryShader);

	glGetShaderiv(geometryShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(geometryShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
		return;
	}



	ID = glCreateProgram();
	glAttachShader(ID, vertexShader);
	glAttachShader(ID, fragmentShader);
	glAttachShader(ID, geometryShader);
	glLinkProgram(ID);
	// print linking errors if any
	glGetProgramiv(ID, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(ID, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
		return;
	}
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
	glDeleteShader(geometryShader);

}

void shaderProgram::use() {
	glUseProgram(this->ID);
}