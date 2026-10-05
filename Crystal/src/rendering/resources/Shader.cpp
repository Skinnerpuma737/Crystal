#include "rendering/resources/Shader.hpp"
#include "SDL3/SDL_gpu.h"
#include "generic/Logger.hpp"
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

	mShaderPtr = Resource<SDL_GPUShader>(SDL_CreateGPUShader(mGpuDevicePtr, &shaderCI), [device = mGpuDevicePtr](RefCounter<SDL_GPUShader> type) mutable {
		Logger::Log("Deallocating Shader");
		SDL_WaitForGPUIdle(device);
		SDL_ReleaseGPUShader(device, type);
			});
}
Shader::~Shader() {
	
	
}

Resource<SDL_GPUShader> Shader::GetShaderPtr() const {
	return mShaderPtr;
}
