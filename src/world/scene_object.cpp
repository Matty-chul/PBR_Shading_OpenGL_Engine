#include <world/scene_object.h>
#include <chrono>

void sceneObject::RenderSceneObject(shaderProgram& shader, sceneCamera& sceneCamera, glm::mat4 ModelTransform) {
	for (unsigned int i = 0; i < meshes.size(); i++)
		meshes[i].renderMesh(shader, sceneCamera, ModelTransform, glm::vec3(1.0f/(2*(i+1)),0.0f,0.0f));

}

std::vector <Mesh>& sceneObject::getMeshes() {
    return meshes;
}

std::vector<Texture>& sceneObject::getTextures() {
    return textures_loaded;
}

void sceneObject::loadModelFromDisk(std::string path) {
    modelLoader Loader;
    Loader.loadModel(path);
    meshes = Loader.getMeshesToLoad();
    textures_loaded = Loader.getTexturesToLoad();
}


void sceneObject::printMeshIndices() {
    for (unsigned int i = 0; i < meshes.size(); i++) {
        Mesh meshToPrint = meshes[i];
        unsigned int indicerange = meshToPrint.indices.size();
        std::cout << "MESH " << i << " INDICES: \n";
        for (unsigned int j = 0; j < indicerange; j++) {
            if (j % 3 == 0) 
                std::cout << "\n";
            std::cout << meshToPrint.indices[j] << " ";
        }
        std::cout<<std::endl;
    }
}

void sceneObject::CountTrianglesPerMesh() {
    printf("Current no. of Meshes in Model %s: %u\n", "CHECK MAIN", meshes.size());

    for (int i = 0; i < meshes.size(); i++) {
        meshes[i].setGlDrawOption(GL_LINE_STRIP);
        printf("No. of vertices  for MESH %d: %u\n", i, meshes[i].vertices.size());
        printf("No. of triangles for MESH %d: %u\n", i, meshes[i].indices.size()/3);
    }
    printf("--------END OF MESH ANALYSIS--------\n\n");
}

void sceneObject::setGLDrawOption(GLenum inputDrawOption) {
    for (unsigned int i = 0; i < meshes.size();i++) {
        meshes[i].setGlDrawOption(inputDrawOption);
    }
}