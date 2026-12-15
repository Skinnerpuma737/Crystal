#pragma once
#include "generic/RefCounter.hpp"
#include "rendering/resources/Buffer.hpp"
#include "rendering/resources/GraphicsPipeline.hpp"
#include "rendering/resources/Sampler.hpp"
#include "rendering/resources/Texture.hpp"

#include <SDL3/SDL_gpu.h>

namespace Cry {
	class GraphicsContext;

	class RenderPass {
	public:
		RenderPass(
			RefCounted<GraphicsContext> contextPtr = nullptr);
		virtual ~RenderPass();

		void Begin();
		void End();

		void BindPipeline(
			GraphicsPipeline& pipeline);
		void BindVertexBuffer(
			Buffer&            buffer,
			const std::size_t& offset);
		void BindIndexBuffer(
			Buffer&            buffer,
			const std::size_t& offset);

		void BindFragmentSampler(
			Sampler& sampler,
			Texture& texture);
		void BindUniformBuffer(
			const ShaderType&    type,
			Buffer&              buffer,
			const std::uint32_t& slot = 0);
		void BindUniformData(
			const ShaderType&    type,
			const void*          data,
			const std::uint32_t& size,
			const std::uint32_t& slot = 0);

		template<typename T>
		inline void BindUniformData(
			const ShaderType&    type,
			const T*             data,
			const std::uint32_t& slot = 0) {
			BindUniformData(type,
							static_cast<const void*>(data),
							sizeof(T),
							slot);
		}

		void DrawIndexed(
			const std::uint32_t& indexCount,
			const std::uint32_t& instanceCount,
			const std::uint32_t& indexOffset  = 0,
			const std::int32_t&  vertexOffset = 0);
		void DrawPrimitives(
			const std::uint32_t& vertexCount,
			const std::uint32_t& instanceCount);

	private:
		SDL_GPUCommandBuffer*       mCommandBufferPtr = nullptr;
		RefCounted<SDL_GPUTexture>  mRenderTargetPtr  = nullptr;

		SDL_GPUColorTargetInfo      mColorInfo;

		RefCounted<GraphicsContext> mGraphicsContextPtr = nullptr;
		static SDL_GPURenderPass*   sRenderPassPtr;
	};
} // namespace Cry
