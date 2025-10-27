

#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h> // include glad to get all the required OpenGL headers

#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <iostream>

#define SHADER_PATH_ROOT "assets/shaders/"

struct shader {
    GLenum type;
    std::string fileContent;
};


class shaderProgram
{
public:

    std::string name;
    // the program ID
    unsigned int program;

    shaderProgram(std::string objName, unsigned int objID) {
        name = objName;
        program = objID;
    }
    
    void use();

    void createShaders(const std::string vertexShaderName, const std::string fragmentShaderName, const std::string geometryShaderName = "");

    std::string readShaderFromFile(const std::string filename);
};

namespace shaderUtils {

    bool checkShaderCompileStatus(int shader);
    bool checkProgramLinkStatus(int programID);
}



#endif