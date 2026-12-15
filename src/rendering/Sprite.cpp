#include "rendering/Sprite.hpp"
#include "Content.hpp"
using namespace Cry;

Sprite::Sprite() {
	mDepth = 0;
	mDimensions = { 256, 256 };
	mSrcRect = { 0, 0, 1, 1 };
	mTint = { 1, 1, 1, 1 };
	mFragmentShader = Content::Load<Cry::Shader>("./core:/CoreSprite.fs");
	mVertexShader = Content::Load<Cry::Shader>("./core:/CoreSprite.vs");
}

Sprite& Sprite::SetDepth(
	const int& depth) {
	mDepth = depth;
	sStateDirty = true;
	return *this;
}

Sprite& Sprite::SetDimensions(
	const glm::vec2& scale) {
	mDimensions = scale;
	return *this;
}

Sprite& Sprite::SetSrcRect(
	const glm::vec4& rect) {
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

Sprite& Sprite::SetTint(
	const glm::vec4& tint) {
	mTint = tint;
	return *this;
}

Sprite& Sprite::SetVertexShader(
	const AssetHandle<Shader>& shader) {
	mVertexShader = shader;
	sStateDirty = true;
	return *this;
}

Sprite& Sprite::SetFragmentShader(
	const AssetHandle<Shader>& shader) {
	mFragmentShader = shader;
	sStateDirty = true;
	return *this;
}

Sprite& Sprite::SetTexture(
	const AssetHandle<Texture>& texture) {
	mTexture = texture;
	Texture& resource = *mTexture;
	mDimensions.x = resource.GetWidth() * mSrcRect.z;
	mDimensions.y = resource.GetHeight() * mSrcRect.w;
	sStateDirty = true;
	return *this;
}

const int& Sprite::GetDepth() const {
	return mDepth;
}

const glm::vec2& Sprite::GetDimensions() const {
	return mDimensions;
}

const glm::vec4 Sprite::GetSrcRect() {
	Texture& texture = (*mTexture);
	const int& width = texture.GetWidth();
	const int& height = texture.GetHeight();

	return glm::vec4{ mSrcRect.x * width, mSrcRect.y * height, mSrcRect.z * width, mSrcRect.w * height };
}

const glm::vec4& Sprite::GetTint() const {
	return mTint;
}
