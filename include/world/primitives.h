#pragma once
#include <core/mesh.h>

enum primitiveType {
	CUBE, PLANE, PYRAMID
};

namespace primitives {

	class primitive {
	public:
		glm::mat4 modelTransform;
		Mesh mesh;
		glm::vec3 color;
		glm::vec3 position;

		primitive();
		void drawPrimitive();
		virtual void constructPrimitiveMesh() = 0;


		glm::mat4* getTransform();
		void translate(const glm::vec3& translationValues, primitive* objectReference = nullptr);
		void rotate(const float& angle, const glm::vec3& rotationAxis, primitive* objectReference = nullptr);
		void scale(glm::vec3 scaleValues, primitive* objectReference = nullptr);
	};

	class cube : public primitive {
	public:
		cube();
		void constructPrimitiveMesh();
	};

	class plane: public primitive {
	public:
		plane();
		void constructPrimitiveMesh();
	};

	class pyramid : public primitive {
	public:
		pyramid();
		void constructPrimitiveMesh();
	};
}

namespace colors {
	#define RED glm::vec3(1.0f,0.0f,0.0f);
	#define GREEN glm::vec3(0.0f,1.0f,0.0f);
	#define BLUE glm::vec3(0.0f, 0.0f, 1.0f);
	#define ORANGE glm::vec3(1.0f, 0.5f, 0.0f);

}