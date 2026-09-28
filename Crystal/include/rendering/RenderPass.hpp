#pragma once
#include <SDL3/SDL_gpu.h>
#include "generic/RefCounter.hpp"
namespace Cry {
	class GraphicsContext;

	class RenderPass {
	public:
		RenderPass(RefCounter<GraphicsContext> contextPtr = nullptr);
		virtual ~RenderPass();

		void Begin();
		void End();

		
	private:

		SDL_GPUCommandBuffer* mCommandBufferPtr = nullptr;
		RefCounter<SDL_GPUTexture> mRenderTargetPtr = nullptr;

		SDL_GPUColorTargetInfo mColorInfo;

		RefCounter<GraphicsContext> mGraphicsContextPtr = nullptr;
		static SDL_GPURenderPass* sRenderPassPtr;
	};
}