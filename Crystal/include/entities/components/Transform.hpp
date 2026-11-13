#pragma once

#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float3.hpp"
namespace Cry {
	struct Transform {
	public:
	
	private:
		glm::vec3 mPosition;
		glm::vec3 mRotation;
		glm::vec3 mScale;
		
		glm::mat4x4 mTransform;
	};
}
