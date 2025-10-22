

#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h> // include glad to get all the required OpenGL headers

#include <string>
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
    unsigned int ID;

    shaderProgram(std::string objName, unsigned int objID) {
        name = objName;
        ID = objID;
    }
    
    void use();

    void linkShaders(const std::string vertexShaderName, const std::string fragmentShaderName);
    void linkShaders(const std::string vertexShaderName, const std::string fragmentShaderName, const std::string geometryShaderName);

    std::string readShaderFromFile(const std::string filename);
};



#endif