#include "entities/components/Transform.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float3.hpp"

using namespace Cry;

Transform::Transform() {
	SetPosition({0,0,0});
	SetRotation({0,0,0});
	SetScale({1,1,1});
}

Transform& Transform::SetPosition(const glm::vec3& position) {
	mPosition = position;
	mDirty = true;
	return *this;
}

Transform& Transform::SetRotation(const glm::vec3& rotation) {
	mRotation = rotation;
	mDirty = true;
	return *this;
}

Transform& Transform::SetScale(const glm::vec3& scale) {
	mScale = scale;
	mDirty = true;
	return *this;
}

Transform& Transform::SetTransform(const glm::mat4x4& transform) {
	mTransform = transform;
	return *this;
}

const glm::vec3& Transform::GetPosition() const {
	return mPosition;
}

const glm::vec3& Transform::GetRotation() const {
	return mRotation;
}

const glm::vec3& Transform::GetScale() const {
	return mScale;
}

const glm::mat4x4& Transform::GetTransform() const {
	return mTransform;
}
