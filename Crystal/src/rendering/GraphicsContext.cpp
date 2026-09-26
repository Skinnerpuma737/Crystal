#include "rendering/GraphicsContext.hpp"
#include <cassert>
using namespace Cry;

RefCounter<GraphicsContext> GraphicsContext::sGraphicsContextPtr = nullptr;

GraphicsContext::GraphicsContext() {
	mWindowPtr = nullptr;
	mGpuDevicePtr = nullptr;
}

void GraphicsContext::Init() {
	sGraphicsContextPtr = this;

	if (!SDL_Init(SDL_INIT_VIDEO)) {

	}

	mWindowPtr = SDL_CreateWindow("Crystal", 1280, 720, 0);

	mGpuDevicePtr = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, false, nullptr);
	if (!mGpuDevicePtr) {
		//
	}

	SDL_ClaimWindowForGPUDevice(mGpuDevicePtr, mWindowPtr);
}

void GraphicsContext::Release() {
	assert(sGraphicsContextPtr.GetReferenceCount() == 1);
	assert(mGpuDevicePtr.GetReferenceCount() == 1);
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