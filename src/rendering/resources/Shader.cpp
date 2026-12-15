#include "rendering/resources/Shader.hpp"

#include "SDL3/SDL_gpu.h"
#include "generic/Logger.hpp"
#include "rendering/GraphicsContext.hpp"

#include <cstdint>

using namespace Cry;

Shader::Shader(
	Stream& stream,
	const ShaderDesc& desc,
	RefCounted<GraphicsContext> context) {
	mGraphicsContextPtr = context;
	if (!mGraphicsContextPtr) {
		mGraphicsContextPtr = GraphicsContext::GetGraphicsContextPtr();
	}

	mGpuDevicePtr = mGraphicsContextPtr->GetGpuDevicePtr();

	std::uint8_t* code = new std::uint8_t[stream.GetSize()];
	stream.Read(code, stream.GetSize());
	SDL_GPUShaderCreateInfo shaderCI = { .code_size = static_cast<std::uint32_t>(stream.GetSize()),
										 .code = static_cast<std::uint8_t*>(code),
										 .entrypoint = desc.EntryPoint,
										 .format = desc.Format,
										 .stage = static_cast<SDL_GPUShaderStage>(desc.Type),
										 .num_samplers = desc.SamplerCount,
										 .num_storage_textures = desc.StorageTextureCount,
										 .num_storage_buffers = desc.StorageBufferCount,
										 .num_uniform_buffers = desc.UniformBufferCount };

	mShaderPtr = Resource<SDL_GPUShader>(SDL_CreateGPUShader(mGpuDevicePtr, &shaderCI),
										 [device = mGpuDevicePtr](RefCounted<SDL_GPUShader> type) mutable {
											 Logger::Log("Deallocating Shader");
											 SDL_WaitForGPUIdle(device);
											 SDL_ReleaseGPUShader(device, type);
										 });

	delete[] code;
}

Shader::~Shader() {}

Resource<SDL_GPUShader> Shader::GetShaderPtr() const {
	return mShaderPtr;
}
