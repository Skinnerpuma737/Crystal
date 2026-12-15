#pragma once
#include "generic/RefCounter.hpp"
#include "generic/Resource.hpp"
#include "io/Stream.hpp"

#include <SDL3/SDL_gpu.h>
#include <cstdint>

namespace Cry {
	class GraphicsContext;

	enum class ShaderType {
		Vertex   = SDL_GPU_SHADERSTAGE_VERTEX,
		Fragment = SDL_GPU_SHADERSTAGE_FRAGMENT,
	};

	struct ShaderDesc {
		// const std::uint8_t* Code;
		// std::size_t CodeSize;
		ShaderType    Type;
		std::uint32_t SamplerCount        = 0;
		std::uint32_t StorageTextureCount = 0;
		std::uint32_t StorageBufferCount  = 0;
		std::uint32_t UniformBufferCount  = 0;

		const char*   EntryPoint          = "main";
		std::uint32_t Format              = SDL_GPU_SHADERFORMAT_SPIRV;
	};

	class Shader {
	public:
		Shader(
			Stream&                     stream,
			const ShaderDesc&           desc,
			RefCounted<GraphicsContext> contextPtr = nullptr);
		virtual ~Shader();
		Resource<SDL_GPUShader> GetShaderPtr() const;

	private:
		RefCounted<GraphicsContext> mGraphicsContextPtr = nullptr;
		RefCounted<SDL_GPUDevice>   mGpuDevicePtr       = nullptr;
		Resource<SDL_GPUShader>     mShaderPtr          = nullptr;
	};
} // namespace Cry
