#pragma once
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL.h>

#include "generic/RefCounter.hpp"

namespace Cry {
	class GraphicsContext {
	public:
		GraphicsContext();
		void Init();
		void Release();

		static RefCounted<GraphicsContext> GetGraphicsContextPtr();
		RefCounted<SDL_GPUDevice> GetGpuDevicePtr();

		SDL_GPUCommandBuffer* GetCommandBuffer();
		RefCounted<SDL_GPUTexture> GetActiveRenderTarget(SDL_GPUCommandBuffer* commandBuffer);
		SDL_GPUTextureFormat GetSwapchainFormat();

	private:

		RefCounted<SDL_GPUDevice> mGpuDevicePtr = nullptr;
		RefCounted<SDL_Window> mWindowPtr = nullptr;

		static RefCounted<GraphicsContext> sGraphicsContextPtr;
	};
}
