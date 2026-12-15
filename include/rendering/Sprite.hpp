#pragma once
#include "Content.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float2.hpp"
#include "glm/ext/vector_float3.hpp"
#include "rendering/resources/Shader.hpp"
#include "rendering/resources/Texture.hpp"

namespace Cry {
	struct Sprite {
	public:
		Sprite();

		Sprite& SetDepth(
			const int& depth);
		Sprite& SetDimensions(
			const glm::vec2& scale);
		Sprite& SetSrcRect(
			const glm::vec4& rect);
		Sprite& SetTint(
			const glm::vec4& tint);

		Sprite& SetVertexShader(
			const AssetHandle<Shader>& shader);
		Sprite& SetFragmentShader(
			const AssetHandle<Shader>& shader);
		Sprite& SetTexture(
			const AssetHandle<Texture>& texture);

		const int&       GetDepth() const;
		const glm::vec2& GetDimensions() const;
		const glm::vec4  GetSrcRect();
		const glm::vec4& GetTint() const;

	private:
		friend class Renderer2D;
		int                  mDepth;
		int                  mLayer;

		AssetHandle<Texture> mTexture;
		AssetHandle<Shader>  mVertexShader;
		AssetHandle<Shader>  mFragmentShader;
		glm::vec2            mDimensions;
		glm::vec4            mSrcRect;
		glm::vec4            mTint;

		inline static bool   sStateDirty           = false;
		bool                 mAssignedInstanceData = false;
	};
} // namespace Cry
