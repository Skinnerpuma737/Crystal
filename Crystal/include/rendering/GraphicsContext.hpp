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

		static RefCounter<GraphicsContext> GetGraphicsContextPtr();
		RefCounter<SDL_GPUDevice> GetGpuDevicePtr();

		SDL_GPUCommandBuffer* GetCommandBuffer();
		RefCounter<SDL_GPUTexture> GetActiveRenderTarget(SDL_GPUCommandBuffer* commandBuffer);
		SDL_GPUTextureFormat GetSwapchainFormat();

	private:

		RefCounter<SDL_GPUDevice> mGpuDevicePtr = nullptr;
		RefCounter<SDL_Window> mWindowPtr = nullptr;

		static RefCounter<GraphicsContext> sGraphicsContextPtr;
	};
}