#include "rendering/resources/Shader.hpp"
#include "SDL3/SDL_gpu.h"
#include "rendering/GraphicsContext.hpp"

using namespace Cry;

Shader::Shader(const ShaderDesc& desc, RefCounter<GraphicsContext> context) {
	mGraphicsContextPtr = context;
	if (!mGraphicsContextPtr)
		mGraphicsContextPtr = GraphicsContext::GetGraphicsContextPtr();

	mGpuDevicePtr = mGraphicsContextPtr->GetGpuDevicePtr();
	
	SDL_GPUShaderCreateInfo shaderCI = {
		.code_size = desc.CodeSize,
		.code = desc.Code,
		.entrypoint = desc.EntryPoint,
		.format = desc.Format,
		.stage = static_cast<SDL_GPUShaderStage>(desc.Type),
		.num_samplers = desc.SamplerCount,
		.num_storage_textures = desc.StorageTextureCount,
		.num_storage_buffers = desc.StorageBufferCount,
		.num_uniform_buffers = desc.UniformBufferCount
	};

	mShaderPtr = RefCounter<SDL_GPUShader>(SDL_CreateGPUShader(mGpuDevicePtr, &shaderCI));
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
