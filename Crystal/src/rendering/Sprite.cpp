#include "rendering/Sprite.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"

using namespace Cry;

Sprite::Sprite() {
	mDepth = 0;
	mPosition = {0,0};
	mRotation = 0;
	mScale = {100,100};
	mSrcRect = {0,0,1,1};
	mTint = {1,1,1,1};
	CreateTransform();
	//mTransform = glm::identity<glm::mat4x4>();
}

Sprite& Sprite::SetDepth(const int &depth) {
	mDepth = depth;
	sStateDirty = true;
	return *this;
}

Sprite& Sprite::SetPosition(const glm::vec2& position) {
	mPosition = position;
	CreateTransform();
	return *this;
}

Sprite& Sprite::SetRotation(const float &rotation) {
	mRotation = rotation;
	CreateTransform();
	return *this;
}

Sprite& Sprite::SetScale(const glm::vec2 &scale) {
	mScale = scale;
	CreateTransform();
	return *this;
}

Sprite& Sprite::SetSrcRect(const glm::vec4 &rect) {
	Texture& texture = *mTexture;
	const int& width = texture.GetWidth();
	const int& height = texture.GetHeight();

	mSrcRect = rect;
	mSrcRect.x /= static_cast<float>(width);
	mSrcRect.z /= static_cast<float>(width);
	mSrcRect.y /= static_cast<float>(height);
	mSrcRect.w /= static_cast<float>(height);
	return *this;
}

Sprite& Sprite::SetTint(const glm::vec4 &tint) {
	mTint = tint;
	return *this;
}

Sprite& Sprite::SetTransform(const glm::mat4x4 &transform) {
	mTransform = transform;
	return *this;
}

Sprite& Sprite::SetVertexShader(const AssetHandle<Shader> &shader) {
	mVertexShader = shader;
	sStateDirty = true;
	return *this;
}

Sprite& Sprite::SetFragmentShader(const AssetHandle<Shader> &shader) {
	mFragmentShader = shader;
	sStateDirty = true;
	return *this;
}

Sprite& Sprite::SetTexture(const AssetHandle<Texture> &texture) {
	mTexture = texture;
	sStateDirty = true;
	return *this;
}

const int& Sprite::GetDepth() const {
	return mDepth;
}

const glm::vec2& Sprite::GetPosition() const {
	return mPosition;
}

const float& Sprite::GetRotation() const {
	return mRotation;
}

const glm::vec2& Sprite::GetScale() const {
	return mScale;
}

const glm::vec4 Sprite::GetSrcRect(){
	Texture& texture = (*mTexture);
	const int& width = texture.GetWidth();
	const int& height = texture.GetHeight();

	return glm::vec4{mSrcRect.x*width,mSrcRect.y*height,mSrcRect.z*width,mSrcRect.w*height};
}

const glm::vec4& Sprite::GetTint() const {
	return mTint;
}

const glm::mat4x4& Sprite::GetTransform() const {
	return mTransform;
}

void Sprite::CreateTransform() {
	mTransform = glm::translate(glm::identity<glm::mat4x4>(), glm::vec3{mPosition.x,mPosition.y,0});
	mTransform = glm::rotate(mTransform, mRotation, glm::vec3{0,0,1});
	mTransform = glm::scale(mTransform, glm::vec3{mScale.x,mScale.y,1});
}
