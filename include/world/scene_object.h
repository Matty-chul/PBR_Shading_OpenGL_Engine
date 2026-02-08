#pragma once
#include <core/mesh.h>
#include <core/model_loader.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class sceneObject {
public:
	sceneObject(std::string path) {
		loadModelFromDisk(path);
	}
	std::vector <Mesh>& getMeshes();
	std::vector <Texture>& getTextures();

	void RenderSceneObject(shaderProgram &shader,sceneCamera &sceneCamera, glm::mat4 modelTransform);
	void CountTrianglesPerMesh();
	void printMeshIndices();
	void setGLDrawOption(GLenum inputDrawOption);

private:
	std::vector <Mesh> meshes;
	std::vector <Texture> textures_loaded;
	std::string directory;
	
	void loadModelFromDisk(std::string path);

	
};
