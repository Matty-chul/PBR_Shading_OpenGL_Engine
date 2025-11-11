
#include <world/primitives.h>


namespace primitives {

	primitive::primitive() {
		modelTransform = glm::mat4(1);
		color = glm::vec3(1.0f,1.0f,0.0f);
		position = glm::vec3(0.0f);
	}

	void primitive::drawPrimitive() {
		return;
	}

	void primitive::translate(const glm::vec3& translationValues, primitive* objectReference) {
		if (objectReference == nullptr)
			objectReference = this;
		this->modelTransform = glm::translate(objectReference->modelTransform, translationValues);
	}

	void primitive::rotate(const float &angle, const glm::vec3 &rotationAxis, primitive* objectReference) {
		if (objectReference == nullptr)
			objectReference = this;
		this->modelTransform = glm::rotate(objectReference->modelTransform, angle, rotationAxis);
	}

	void primitive::scale(glm::vec3 scaleValues, primitive* objectReference) {
		if (objectReference == nullptr)
			objectReference = this;
		this->modelTransform = glm::scale(objectReference->modelTransform, scaleValues);
	}
	glm::mat4* primitive::getTransform() {
		return &modelTransform;
	}

	cube::cube() {
		constructPrimitiveMesh();
		mesh.setupMesh();
	}

	void cube::constructPrimitiveMesh() {

		std::vector <Vertex> cubeVertices = {
		   Vertex(glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(0.0f, 0.0f)),
		   Vertex(glm::vec3(0.5f, -0.5f, -0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(1.0f, 0.0f)),
		   Vertex(glm::vec3(0.5f,  0.5f, -0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(1.0f, 1.0f)),
		   Vertex(glm::vec3(-0.5f,  0.5f, -0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(0.0f, 1.0f)),

		   Vertex(glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(0.0f, 0.0f)),
		   Vertex(glm::vec3(0.5f, -0.5f,  0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(1.0f, 0.0f)),
		   Vertex(glm::vec3(0.5f,  0.5f,  0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(1.0f, 1.0f)),
		   Vertex(glm::vec3(-0.5f,  0.5f,  0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(0.0f, 1.0f)),
		};

		std::vector <unsigned int> cubeIndices = {
			0, 1, 2,  2, 3, 0,
			4, 5, 6,  6, 7, 4,
			4, 5, 1,  1, 0, 4,
			7, 6, 2,  2, 3, 7,
			5, 6, 2,  2, 1, 5,
			4, 7, 3,  3, 0, 4
		};

		mesh.vertices = cubeVertices;
		mesh.indices = cubeIndices;
	}

	plane::plane() {
		constructPrimitiveMesh();
		mesh.setupMesh();
	}
	
	void plane::constructPrimitiveMesh() {
		std::vector <Vertex> planeVertices = {
		Vertex(glm::vec3(-1.0f, 0.0f, 0.0f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(0.0f, 0.0f)),
		Vertex(glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(1.0f, 0.0f)),
		Vertex(glm::vec3(-1.0f, 2.0f,  0.0f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(0.0f, -1.0f)),
		Vertex(glm::vec3(1.0f, 2.0f,  0.0f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(1.0f, -1.0f))
		};

		std::vector <unsigned int> planeIndices = {
			0, 1, 2,
			2, 3, 1
		};
		
		mesh.vertices = planeVertices;
		mesh.indices = planeIndices;
	}

	pyramid::pyramid() {
		constructPrimitiveMesh();
		mesh.setupMesh();
	}

	void pyramid::constructPrimitiveMesh() {

		std::vector<Vertex> pyramidVertices = {
		   Vertex(glm::vec3(-0.5f, 0.0f,  0.5f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 1.0f, 0.0f), glm::vec2(0.0f, 0.0f)),
		   Vertex(glm::vec3(0.0f, 1.5f,  0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.2f, 0.2f, 0.0f), glm::vec2(0.5f, -1.0f)),
		   Vertex(glm::vec3(0.5f,  0.0f,  0.5f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 1.0f, 0.0f), glm::vec2(1.0f, 0.0f)),
		   Vertex(glm::vec3(0.5f,  0.0f,  -0.5f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 1.0f, 0.0f), glm::vec2(1.0f, 0.0f)),
		   Vertex(glm::vec3(-0.5f, 0.0f, -0.5f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(1.0f, 1.0f, 0.0f), glm::vec2(0.0f, 0.0f)),

		};

		std::vector<unsigned int> pyramidIndices = {

			0, 1, 2,
			2, 1, 3,
			3, 1, 4,
			4, 1, 0,
			2, 0, 4,
			2, 4, 3
		};


		mesh.vertices = pyramidVertices;
		mesh.indices = pyramidIndices;
	}
}

