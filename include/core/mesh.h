#pragma once

#include <glad/glad.h> 
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <core/shaders.h>
#include <core/camera.h>
#include <core/texture.h>
#include <vector>


#define DEFAULT_VERTEX_COLOR glm::vec3(0.0f,1.0f,1.0f);

struct Vertex {

    glm::vec3 position;
    glm::vec3 normal;
    glm::vec3 color;
    glm::vec2 texCoords;

    Vertex();
    Vertex(glm::vec3 inputPosition, glm::vec3 inputNormal = glm::vec3(0.0f), glm::vec3 inputColor = glm::vec3(0.0f,1.0f,1.0f), glm::vec2 inputTexCoords = glm::vec2(0.0f,0.0f));
};


class Mesh {
public:
    // mesh data
    std::vector <Vertex>       vertices;
    std::vector <unsigned int> indices;
    std::vector <Texture>      textures;
    
    unsigned int meshTexture;
    GLenum glDrawOption;

    Mesh();
    Mesh(std::vector<Vertex> &vertices, std::vector<unsigned int> &indices);
    Mesh(std::vector<Vertex> &vertices, std::vector<unsigned int> &indices, std::vector<Texture> &textures);

    void attach2D_Texture(std::string &textureLocation);

    void renderMesh(shaderProgram shaderP, sceneCamera renderCamera, glm::mat4 meshModelTransform);
    void renderMesh(shaderProgram shaderP, sceneCamera renderCamera, glm::mat4 meshModelTransform, glm::vec3 objectColor);
    void renderMeshWithSingleLight(shaderProgram shaderP, sceneCamera renderCamera, glm::mat4 meshModelTransform, glm::vec3 objectColor, glm::vec3& lightPosition);
    void setGlDrawOption(GLenum inputdrawOption);
    void setupMesh();
    //void Draw(shaderProgram& shader);
private:
    //  render data
    unsigned int VAO, VBO, EBO, lightVAO;

    

    
};

