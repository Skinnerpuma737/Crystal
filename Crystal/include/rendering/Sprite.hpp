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

		Sprite& SetDepth(const int& depth);
		Sprite& SetPosition(const glm::vec2& position);
		Sprite& SetRotation(const float& rotation);
		Sprite& SetScale(const glm::vec2& scale);
		Sprite& SetSrcRect(const glm::vec4& rect);
		Sprite& SetTint(const glm::vec4& tint);
		Sprite& SetTransform(const glm::mat4x4& transform);

		Sprite& SetVertexShader(const AssetHandle<Shader>& shader);
		Sprite& SetFragmentShader(const AssetHandle<Shader>& shader);
		Sprite& SetTexture(const AssetHandle<Texture>& texture);

		const int& GetDepth() const;
		const glm::vec2& GetPosition() const;
		const float& GetRotation() const;
		const glm::vec2& GetScale() const;
		const glm::vec4& GetSrcRect() const;
		const glm::vec4& GetTint() const;
		const glm::mat4x4& GetTransform() const;

	private:
		void CreateTransform();

		friend class Renderer2D;
		int mDepth;
		
		AssetHandle<Texture> mTexture;
		AssetHandle<Shader> mVertexShader;
		AssetHandle<Shader> mFragmentShader;
		glm::vec2 mPosition;
		float mRotation;
		glm::vec2 mScale;
		glm::vec4 mSrcRect;
		glm::mat4x4 mTransform;
		glm::vec4 mTint;

		inline static bool sStateDirty = false;
		bool mAssignedInstanceData = false;
	};
}
