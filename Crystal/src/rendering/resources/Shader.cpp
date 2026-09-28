#include "rendering/resources/Shader.hpp"
#include "rendering/GraphicsContext.hpp"

using namespace Cry;

Shader::Shader(const SDL_GPUShaderCreateInfo& desc, RefCounter<GraphicsContext> context) {
	mGraphicsContextPtr = context;
	if (!mGraphicsContextPtr)
		mGraphicsContextPtr = GraphicsContext::GetGraphicsContextPtr();

	mGpuDevicePtr = mGraphicsContextPtr->GetGpuDevicePtr();

	mShaderPtr = RefCounter<SDL_GPUShader>(SDL_CreateGPUShader(mGpuDevicePtr, &desc));
}
Shader::~Shader() {
	if (!mShaderPtr || mShaderPtr.GetReferenceCount() > 1)
		return;

	SDL_WaitForGPUIdle(mGpuDevicePtr);
	SDL_ReleaseGPUShader(mGpuDevicePtr, mShaderPtr);
}

RefCounter<SDL_GPUShader> Shader::GetShaderPtr() const {
	return mShaderPtr;
}