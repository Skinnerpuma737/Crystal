#pragma once
#include <SDL3/SDL_gpu.h>
#include "generic/RefCounter.hpp"

namespace Cry {
	class GraphicsContext;
	class Shader {
	public:
		Shader(const SDL_GPUShaderCreateInfo& desc, RefCounter<GraphicsContext> contextPtr = nullptr);
		virtual ~Shader();
		RefCounter<SDL_GPUShader> GetShaderPtr() const;
	private:
		RefCounter<GraphicsContext> mGraphicsContextPtr = nullptr;
		RefCounter<SDL_GPUDevice> mGpuDevicePtr = nullptr;
		RefCounter<SDL_GPUShader> mShaderPtr = nullptr;
	};
}