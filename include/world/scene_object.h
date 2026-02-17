#pragma once
#include <world/primitives.h>
#include <loader/model_loader.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class sceneObject {
private:
	std::string objectName;
	glm::vec3   objectColor;
	std::string objectProgram;

	glm::mat4 modelTransform;
	glm::vec3 objectPosition;
	glm::vec3 objectRotation;
	glm::vec3 objectScale;

	std::vector <Mesh> meshes;
	std::vector <Texture> textures_loaded;
	std::string directory;

	void applyTransforms();
	void resetTransforms();
public:
	//CONSTRUCTORS
	sceneObject();
	sceneObject(std::string path);

	//MISCELLANEOUS
	void loadFromDisk(std::string path);
	void loadFromPrimitive(const int& PrimitiveType);
	void Render(shaderProgram& shader, sceneCamera& sceneCamera);
	void RenderWithSingleLight(shaderProgram& shader, sceneCamera& sceneCamera, glm::vec3& lighPosition);

	//GETTERS
	std::vector <Mesh>& getMeshes();
	std::vector <Texture>& getTextures();
	std::string getObjectName() const;
	glm::vec3 getObjectPosition() const;
	glm::vec3 getObjectRotation() const;
	glm::vec3 getObjectScale() const;
	glm::vec3 getObjectColor() const;
	
	//SETTERS
	void setGLDrawOption(GLenum inputDrawOption);
	void setObjectName(const std::string name);
	void setObjectColor(const glm::vec3& color);
	void setObjectProgram(const std::string programName);
	void setObjectPosition(const glm::vec3& position);
	void setObjectRotation(const glm::vec3& rotation);
	void setObjectScale(const glm::vec3& scale);



	
};
