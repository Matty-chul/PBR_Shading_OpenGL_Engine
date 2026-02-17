#include <world/scene_object.h>
#include <loader/model_loader.h>


sceneObject::sceneObject() {
    objectName = "N/A";
    objectColor = glm::vec3(0.0f, 0.8f, 0.8f);
    objectProgram = "DefaultProgram";

    modelTransform = glm::mat4(1.0f);
    objectPosition = glm::vec3(0.0f);
    objectRotation = glm::vec3(0.0f);
    objectScale    = glm::vec3(1.0f);

    meshes = {};
    textures_loaded = {};
    directory = "";
}

sceneObject::sceneObject(std::string path) {
    loadFromDisk(path);
    objectColor = glm::vec3(0.0f, 0.8f, 0.8f);

    modelTransform = glm::mat4(1.0f);
    objectPosition = glm::vec3(0.0f);
    objectRotation = glm::vec3(0.0f);
    objectScale = glm::vec3(1.0f);

    objectProgram = "TextureProgram";

}

void sceneObject::loadFromDisk(std::string path) {
    modelLoader Loader;
    Loader.loadModel(path);
    meshes = Loader.getMeshesToLoad();
    textures_loaded = Loader.getTexturesToLoad();
    objectName = Loader.getDirectory();
    directory = objectName;
}

void sceneObject::loadFromPrimitive(const int& PrimitiveType) {
    switch (PrimitiveType) {
        case CUBE:    { primitives::cube cubeToLoad; meshes.push_back(cubeToLoad.mesh); objectName = "Cube"; break; }
        case PLANE:   { primitives::plane planeToLoad; meshes.push_back(planeToLoad.mesh); objectName = "Plane"; break; }
        case PYRAMID: { primitives::pyramid pyramidToLoad; meshes.push_back(pyramidToLoad.mesh);objectName = "Pyramid"; break; }
        default:      { break; }
    }
    directory = "";
}

void sceneObject::applyTransforms() {
    modelTransform = glm::translate(modelTransform, objectPosition);
    if (objectRotation.x > 0.001f) modelTransform = glm::rotate(modelTransform, objectRotation.x, glm::vec3(1.0f, 0.0f, 0.0f));
    if (objectRotation.y > 0.001f) modelTransform = glm::rotate(modelTransform, objectRotation.y, glm::vec3(0.0f, 1.0f, 0.0f));
    if (objectRotation.z > 0.001f) modelTransform = glm::rotate(modelTransform, objectRotation.z, glm::vec3(0.0f, 0.0f, 1.0f));
    if (objectScale!=glm::vec3(1.0f)) modelTransform = glm::scale(modelTransform, objectScale);
}

void sceneObject::resetTransforms() {
    modelTransform = glm::mat4(1);
}


void sceneObject::Render(shaderProgram& shader, sceneCamera& sceneCamera) {
    applyTransforms();
	for (unsigned int i = 0; i < meshes.size(); i++)
		meshes[i].renderMesh(shader, sceneCamera, modelTransform, objectColor);
    resetTransforms();

}

void sceneObject::RenderWithSingleLight(shaderProgram& shader, sceneCamera& sceneCamera, glm::vec3& lightPosition) {
    applyTransforms();
    for (unsigned int i = 0; i < meshes.size(); i++)
        meshes[i].renderMeshWithSingleLight(shader, sceneCamera, modelTransform, objectColor, lightPosition);
    resetTransforms();
}

std::vector <Mesh>& sceneObject::getMeshes() {
    return meshes;
}

std::vector<Texture>& sceneObject::getTextures() {
    return textures_loaded;
}

std::string sceneObject::getObjectName() const {
    return objectName;
}

glm::vec3 sceneObject::getObjectPosition() const{
    return objectPosition;
}

glm::vec3 sceneObject::getObjectRotation() const {
    return objectRotation;
}

glm::vec3 sceneObject::getObjectScale() const {
    return objectScale;
}

glm::vec3 sceneObject::getObjectColor() const {
    return objectColor;
}

void sceneObject::setGLDrawOption(GLenum inputDrawOption) {
    for (unsigned int i = 0; i < meshes.size();i++) {
        meshes[i].setGlDrawOption(inputDrawOption);
    }
}

void sceneObject::setObjectName(const std::string name) {
    objectName = name;
}

void sceneObject::setObjectProgram(const std::string programName) {
    objectProgram = programName;
}

void sceneObject::setObjectColor(const glm::vec3& color) {
    objectColor = color;
}

void sceneObject::setObjectPosition(const glm::vec3& position) {
    objectPosition = position;
}

void sceneObject::setObjectRotation(const glm::vec3& rotation) {
    objectRotation = rotation;
}

void sceneObject::setObjectScale(const glm::vec3& scale) {
    objectScale = scale;
}