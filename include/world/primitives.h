#pragma once
#include <core/mesh.h>


namespace primitives {

	class primitive {
	public:
		glm::mat4 modelTransform;
		Mesh mesh;
		primitive();
		void drawPrimitive();
		virtual void constructPrimitiveMesh() = 0;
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