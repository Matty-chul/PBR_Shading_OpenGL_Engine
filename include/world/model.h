#pragma once
#include <core/mesh.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class Model {
public:
	Model(std::string path) {
		loadModel(path);
	}
	void RenderModel(shaderProgram &shader,sceneCamera &sceneCamera, glm::mat4 modelTransform);
	void CountTrianglesPerMesh();
	void printMeshIndices();
	void setGLDrawOption(GLenum inputDrawOption);
private:
	std::vector <Mesh> meshes;
	std::vector <Texture> textures_loaded;
	std::string directory;
	
	void loadModel(std::string path);
	void processNode(aiNode *node, const aiScene *scene);
	Mesh processMesh(aiMesh *mesh, const aiScene *scene);
	std::vector<Texture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName);

	
};
