#pragma once
#include "generic/RefCounter.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_gpu.h>
#include <cstdint>

namespace Cry {
	class GraphicsContext {
	public:
		GraphicsContext();
		void Init();
		void Release();

		static RefCounted<GraphicsContext> GetGraphicsContextPtr();
		RefCounted<SDL_GPUDevice> GetGpuDevicePtr();

		SDL_GPUCommandBuffer* GetCommandBuffer();
		RefCounted<SDL_GPUTexture> GetActiveRenderTarget(
			SDL_GPUCommandBuffer* commandBuffer);
		SDL_GPUTextureFormat GetSwapchainFormat();

		void SetWindowSize(
			const int& width,
			const int& height);

	private:
		RefCounted<SDL_GPUDevice> mGpuDevicePtr = nullptr;
		RefCounted<SDL_Window> mWindowPtr = nullptr;

		std::uint32_t mWidth = 768;
		std::uint32_t mHeight = 896;

		static RefCounted<GraphicsContext> sGraphicsContextPtr;
	};
} // namespace Cry
