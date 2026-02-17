#include <core/mesh.h>

Vertex::Vertex() {
    position = glm::vec3(0);
    normal = glm::vec3(0);
    color = glm::vec3(0);
    texCoords = glm::vec2(0);
}

Vertex::Vertex(glm::vec3 inputPosition, glm::vec3 inputNormal, glm::vec3 inputColor, glm::vec2 inputTexCoords) {
    position = inputPosition;
    normal = inputNormal;
    color = inputColor;
    texCoords = inputTexCoords;
}


Mesh::Mesh() {
    this->vertices = {};
    this->indices = {};

    glDrawOption = GL_TRIANGLES;
    meshTexture = 0;
    VAO, lightVAO, VBO, EBO = 0;

}

Mesh::Mesh(std::vector<Vertex> &vertices, std::vector<unsigned int> &indices)
{
    this->vertices = vertices;
    this->indices = indices;

    glDrawOption = GL_TRIANGLES;
    setupMesh();
}



Mesh::Mesh(std::vector<Vertex> &vertices, std::vector<unsigned int> &indices, std::vector<Texture> &textures)
{
    this->vertices = vertices;
    this->indices = indices;
    this->textures = textures;

    glDrawOption = GL_TRIANGLES;
    setupMesh();
}

void Mesh::setGlDrawOption(GLenum inputDrawOption) {
    glDrawOption = inputDrawOption;
}

void Mesh::setupMesh()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), &vertices[0], GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), &indices[0], GL_STATIC_DRAW);

    // vertex positions
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    // vertex normals
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));

    // vertex colors
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));

    // vertex texture coords
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoords));

    //lightVAO
    glGenVertexArrays(1, &lightVAO);
    glBindVertexArray(lightVAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);

    glBindVertexArray(0);
}

void Mesh::renderMesh(shaderProgram shaderP, sceneCamera renderCamera, glm::mat4 meshModelTransform) {
    shaderP.use();

    if (textures.size()!=0) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textures[0].id);
        glUniform1i(glGetUniformLocation(shaderP.program, "texture_diffuse"), 0);
    }

    {//MODEL TRANSFORM
        unsigned int transformLoc = glGetUniformLocation(shaderP.program, "model");
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(meshModelTransform));
    }


    {//VIEW TRANSFORM
        glm::mat4 view;
        view = renderCamera.getViewTransform();
        unsigned int viewLoc = glGetUniformLocation(shaderP.program, "view");
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    }

    {//PROJECTION TRANSFORM

        glm::mat4 projection;
        projection = renderCamera.getPrespectiveTransform();
        unsigned int projectionLoc = glGetUniformLocation(shaderP.program, "projection");
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
    }

    glBindVertexArray(VAO);
    glDrawElements(glDrawOption, indices.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Mesh::renderMesh(shaderProgram shaderP, sceneCamera renderCamera ,glm::mat4 meshModelTransform, glm::vec3 objectColor) {
    shaderP.use();

    if (meshTexture) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, meshTexture);
        glUniform1i(glGetUniformLocation(shaderP.program, "texture_diffuse"), 0);
    }

    {//MODEL TRANSFORM
        unsigned int transformLoc = glGetUniformLocation(shaderP.program, "model");
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(meshModelTransform));
    }


    {//VIEW TRANSFORM
        glm::mat4 view;
        view = renderCamera.getViewTransform();
        unsigned int viewLoc = glGetUniformLocation(shaderP.program, "view");
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    }

    {//PROJECTION TRANSFORM

        glm::mat4 projection;
        projection = renderCamera.getPrespectiveTransform();
        unsigned int projectionLoc = glGetUniformLocation(shaderP.program, "projection");
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
    }

    {//PASS COLOUR
        unsigned int colorLoc = glGetUniformLocation(shaderP.program, "objectColor");
        glUniform3fv(colorLoc, 1, glm::value_ptr(objectColor));
    }

    {//PASS LIGHTING (where applicable)
        unsigned int lightLoc = glGetUniformLocation(shaderP.program, "lightColor");
        glUniform3fv(lightLoc, 1, glm::value_ptr(glm::vec3(1.0f)));
    }


    glBindVertexArray(VAO);
    glDrawElements(glDrawOption, indices.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Mesh::renderMeshWithSingleLight(shaderProgram shaderP, sceneCamera renderCamera, glm::mat4 meshModelTransform, glm::vec3 objectColor, glm::vec3& lightPosition) {
    shaderP.use();

    if (meshTexture) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, meshTexture);
        glUniform1i(glGetUniformLocation(shaderP.program, "texture_diffuse"), 0);
    }

    {//MODEL TRANSFORM
        unsigned int transformLoc = glGetUniformLocation(shaderP.program, "model");
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(meshModelTransform));
    }


    {//VIEW TRANSFORM
        glm::mat4 view;
        view = renderCamera.getViewTransform();
        unsigned int viewLoc = glGetUniformLocation(shaderP.program, "view");
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    }

    {//PROJECTION TRANSFORM

        glm::mat4 projection;
        projection = renderCamera.getPrespectiveTransform();
        unsigned int projectionLoc = glGetUniformLocation(shaderP.program, "projection");
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
    }

    {//PASS COLOUR
        unsigned int colorLoc = glGetUniformLocation(shaderP.program, "objectColor");
        glUniform3fv(colorLoc, 1, glm::value_ptr(objectColor));
    }

    {//PASS LIGHTING (where applicable)
        unsigned int lightLoc = glGetUniformLocation(shaderP.program, "lightColor");
        glUniform3fv(lightLoc, 1, glm::value_ptr(glm::vec3(1.0f)));
    }

    {//PASS LIGHT POSITION (diffuse lighting)

        unsigned int lightPositionLoc = glGetUniformLocation(shaderP.program, "lightPosition");
        glUniform3fv(lightPositionLoc, 1, glm::value_ptr(lightPosition));
    }

    {//PASS EYE (camera) POSITION (specular lighting)

        unsigned int eyePositionLoc = glGetUniformLocation(shaderP.program, "eyePosition");
        glUniform3fv(eyePositionLoc, 1, glm::value_ptr(renderCamera.cameraPos));
    }


    glBindVertexArray(VAO);
    glDrawElements(glDrawOption, indices.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);

}

void  Mesh::attach2D_Texture(std::string &textureLocation) {
    meshTexture = texture::create2D_RGB_Texture(textureLocation);
}

