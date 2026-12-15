#pragma once

#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float3.hpp"

namespace Cry {
	struct Transform {
	public:
		Transform();

		/**
		 * @brief
		 * Sets the position of the transform
		 * @param position The position to set the transform
		 * @returns This Transform
		 */
		Transform& SetPosition(
			const glm::vec3& position);

		/**
		 * @brief
		 * Sets the rotation of the transform
		 * @details
		 * Rotation is in radians
		 * @param rotation The rotation to set the transform
		 * @returns This Transform
		 */
		Transform& SetRotation(
			const glm::vec3& rotation);

		/**
		 * @brief
		 * Sets the scale of the transform
		 * @param scale The scale to set the transform
		 * @returns This Transform
		 */
		Transform& SetScale(
			const glm::vec3& scale);

		/**
		 * @brief
		 * Sets the transform matrix of the transform
		 * @details
		 * Highly not recommended to use, just for hacky things
		 * @param transform The transform matrix to set the transform
		 * @returns This Transform
		 */
		Transform& SetTransform(
			const glm::mat4x4& transform);

		/**
		 * @brief
		 * Gets the position of the transform
		 * @returns The position
		 */
		const glm::vec3& GetPosition() const;

		/**
		 * @brief
		 * Gets the rotation of the transform
		 * @returns The rotation
		 */
		const glm::vec3& GetRotation() const;

		/**
		 * @brief
		 * Gets the scale of the transform
		 * @returns The scale
		 */
		const glm::vec3& GetScale() const;

		/**
		 * @brief
		 * Gets the transform matrix of the transform
		 * @returns The transform matrix
		 */
		const glm::mat4x4& GetTransform() const;

	private:
		friend class TransformSystem;
		glm::vec3 mPosition;
		glm::vec3 mRotation;
		glm::vec3 mScale;

		glm::mat4x4 mTransform;
		bool mDirty;
	};
} // namespace Cry
