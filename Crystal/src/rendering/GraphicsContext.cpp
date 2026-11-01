#include "rendering/GraphicsContext.hpp"
#include <cassert>
#include <SDL3/SDL_error.h>
#include "generic/Logger.hpp"
using namespace Cry;

RefCounter<GraphicsContext> GraphicsContext::sGraphicsContextPtr = nullptr;

GraphicsContext::GraphicsContext() {
	mWindowPtr = nullptr;
	mGpuDevicePtr = nullptr;
}

void GraphicsContext::Init() {
	sGraphicsContextPtr = this;

	if (!SDL_Init(SDL_INIT_VIDEO)) {
		Logger::LogError(SDL_GetError());
	}

	mWindowPtr = SDL_CreateWindow("Crystal", 1280, 720, 0);

	mGpuDevicePtr = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, false, nullptr);
	if (!mGpuDevicePtr) {
		Logger::LogError(SDL_GetError());
	}


	SDL_ClaimWindowForGPUDevice(mGpuDevicePtr, mWindowPtr);
}

void GraphicsContext::Release() {
	if (sGraphicsContextPtr.GetReferenceCount() > 1) {
		Logger::LogWarning("GraphicsContext was released but sGraphicsContextPtr still has references");
		throw;
	}
	if (mGpuDevicePtr.GetReferenceCount() > 1) {
		Logger::LogWarning("GraphicsContext was released but mGpuDevicePtr still has references");
		throw;
	}
	SDL_WaitForGPUIdle(mGpuDevicePtr);

	SDL_ReleaseWindowFromGPUDevice(mGpuDevicePtr, mWindowPtr);


	SDL_DestroyGPUDevice(mGpuDevicePtr);
	SDL_DestroyWindow(mWindowPtr);
	SDL_Quit();
}

RefCounter<GraphicsContext> GraphicsContext::GetGraphicsContextPtr() {
	return sGraphicsContextPtr;
}

RefCounter<SDL_GPUDevice> GraphicsContext::GetGpuDevicePtr() {
	return mGpuDevicePtr;
}

SDL_GPUCommandBuffer* GraphicsContext::GetCommandBuffer() {
	return SDL_AcquireGPUCommandBuffer(mGpuDevicePtr);
}
//todo rendertargets
RefCounter<SDL_GPUTexture> GraphicsContext::GetActiveRenderTarget(SDL_GPUCommandBuffer* commandBuffer) {
	SDL_GPUTexture* texture = nullptr;
	std::uint32_t width = 1280;
	std::uint32_t height = 720;
	SDL_WaitAndAcquireGPUSwapchainTexture(commandBuffer, mWindowPtr, &texture, &width, &height);
	return texture;
}

SDL_GPUTextureFormat Cry::GraphicsContext::GetSwapchainFormat() {
	return SDL_GetGPUSwapchainTextureFormat(mGpuDevicePtr, mWindowPtr);
}
