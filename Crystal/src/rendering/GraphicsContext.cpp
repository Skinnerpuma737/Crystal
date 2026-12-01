#include "rendering/GraphicsContext.hpp"

#include "SDL3/SDL_gpu.h"
#include "SDL3/SDL_oldnames.h"
#include "SDL3/SDL_video.h"
#include "generic/Logger.hpp"

#include <SDL3/SDL_error.h>
#include <cassert>
#include <cstdint>
using namespace Cry;

RefCounted<GraphicsContext> GraphicsContext::sGraphicsContextPtr = nullptr;

GraphicsContext::GraphicsContext() {
	mWindowPtr = nullptr;
	mGpuDevicePtr = nullptr;
}

void GraphicsContext::Init() {
	sGraphicsContextPtr = this;

	if (!SDL_Init(SDL_INIT_VIDEO)) {
		Logger::LogError(SDL_GetError());
	}

	mWindowPtr = SDL_CreateWindow("Crystal", mWidth, mHeight, 0);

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

RefCounted<GraphicsContext> GraphicsContext::GetGraphicsContextPtr() {
	return sGraphicsContextPtr;
}

RefCounted<SDL_GPUDevice> GraphicsContext::GetGpuDevicePtr() {
	return mGpuDevicePtr;
}

SDL_GPUCommandBuffer* GraphicsContext::GetCommandBuffer() {
	return SDL_AcquireGPUCommandBuffer(mGpuDevicePtr);
}

// todo rendertargets
RefCounted<SDL_GPUTexture> GraphicsContext::GetActiveRenderTarget(
	SDL_GPUCommandBuffer* commandBuffer) {
	SDL_GPUTexture* texture = nullptr;
	std::uint32_t w, h;
	SDL_WaitAndAcquireGPUSwapchainTexture(commandBuffer, mWindowPtr, &texture, &w, &h);
	return texture;
}

SDL_GPUTextureFormat Cry::GraphicsContext::GetSwapchainFormat() {
	return SDL_GetGPUSwapchainTextureFormat(mGpuDevicePtr, mWindowPtr);
}

void GraphicsContext::SetWindowSize(
	const int& width,
	const int& height) {
	SDL_WaitForGPUIdle(mGpuDevicePtr);
	mWidth = static_cast<std::uint32_t>(width);
	mHeight = static_cast<std::uint32_t>(height);
	SDL_SetWindowResizable(mWindowPtr, true);
	SDL_SyncWindow(mWindowPtr);
	SDL_SetWindowSize(mWindowPtr, mWidth, mHeight);
	SDL_SyncWindow(mWindowPtr);
	SDL_SetWindowResizable(mWindowPtr, false);
	SDL_SyncWindow(mWindowPtr);
}
