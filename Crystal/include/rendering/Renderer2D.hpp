#pragma once

#include "Content.hpp"
#include "entities/Entity.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "rendering/RenderPass.hpp"
#include "rendering/resources/Buffer.hpp"
#include "rendering/resources/GraphicsPipeline.hpp"
#include "rendering/resources/Sampler.hpp"
#include "rendering/resources/Shader.hpp"
#include "rendering/resources/Texture.hpp"

#include <functional>
#include <utility>
#include <vector>

namespace Cry {
	struct Sprite;

	class Renderer2D {
	public:
		class IRenderLayer {
			friend class Renderer2D;

		public:
			IRenderLayer(
				AssetHandle<Shader> fragment,
				AssetHandle<Shader> vertex);
			virtual ~IRenderLayer() = default;

		protected:
			virtual void CreateRenderData(
				const std::vector<Entity>& sprites) = 0;
			virtual void UpdateRenderData(
				const std::vector<Entity>& sprites) = 0;
			virtual void BindRenderData(
				RenderPass& renderPass) = 0;

		private:
			AssetHandle<Shader> mFragmentShader;
			AssetHandle<Shader> mVertexShader;

			std::uint32_t       mShaderInstance = 0;
		};

	private:
		struct StateHash {
		public:
			template<typename T, typename U>
			std::size_t operator ()(
				const std::pair<T, U>& val) const {
				std::size_t hashT = std::hash<T>{}(val.first);
				return (hashT << 1) + hashT + std::hash<U>{}(val.second);
			}
		};

		struct FrameData {
			std::uint32_t StartInstance;
			std::uint32_t ShaderInstance;
			std::uint32_t Padding2;
			std::uint32_t Padding3;
			glm::mat4x4   Projection;
			glm::mat4x4   View;
		};

		struct InstanceData {
			glm::mat4x4 Transform;
			glm::vec4   SrcRect;
			glm::vec4   Tint;
		};

		struct GraphicsState {
			std::uint32_t                       Count;
			AssetHandle<Texture>                Texture;
			GraphicsPipeline*                   Pipeline;
			IRenderLayer*                       Layer;
			std::pair<std::size_t, std::size_t> PipelineID;
		};

	public:
		Renderer2D(
			const float&       width,
			const float&       height,
			const std::size_t& instanceBufferSize = 1024 * 1024);
		virtual ~Renderer2D();

		void AddRenderLayer(
			std::unique_ptr<IRenderLayer> layer);
		void SetView(
			const glm::mat4x4& view);
		void Render();

	private:
		std::vector<InstanceData>  mInstances{10000,InstanceData{}};
		std::vector<Entity>        mSprites;
		std::vector<GraphicsState> mStateSwaps;

		std::map<std::pair<std::size_t, std::size_t>,
				 std::unique_ptr<IRenderLayer>>
			mRenderLayers;

		std::map<std::pair<std::size_t, std::size_t>, GraphicsPipeline*>
				   mCachedPipelineStates = {};

		FrameData  mFrame;

		RenderPass mRenderPass;
		Sampler    mSampler;
		Buffer     mInstanceBuffer;
	};
} // namespace Cry
