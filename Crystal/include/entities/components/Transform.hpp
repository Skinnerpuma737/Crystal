#pragma once

#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float3.hpp"

namespace Cry {
	struct Transform {
	public:
		Transform();

		Transform& SetPosition(
			const glm::vec3& position);
		Transform& SetRotation(
			const glm::vec3& rotation);
		Transform& SetScale(
			const glm::vec3& scale);
		Transform& SetTransform(
			const glm::mat4x4& transform);

		const glm::vec3&   GetPosition() const;
		const glm::vec3&   GetRotation() const;
		const glm::vec3&   GetScale() const;
		const glm::mat4x4& GetTransform() const;

	private:
		friend class TransformSystem;
		glm::vec3   mPosition;
		glm::vec3   mRotation;
		glm::vec3   mScale;

		glm::mat4x4 mTransform;
		bool        mDirty;
	};
} // namespace Cry
