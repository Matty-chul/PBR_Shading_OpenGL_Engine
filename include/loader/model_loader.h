#pragma once
#include <string>
#include <core/mesh.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class modelLoader {
public:
	void loadModel(std::string path);
	void processNode(aiNode* node, const aiScene* scene);
	Mesh processMesh(aiMesh* mesh, const aiScene* scene);
	std::vector<Texture> processMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName);

	std::vector <Mesh> getMeshesToLoad() const;
	std::vector <Texture> getTexturesToLoad() const;
	std::string getDirectory() const;

private:
	std::vector <Mesh> meshesToLoad;
	std::vector <Texture> texturesToLoad;
	std::string directory;
};