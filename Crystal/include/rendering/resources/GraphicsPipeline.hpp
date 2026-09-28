#pragma once
#include <SDL3/SDL_gpu.h>
#include "generic/RefCounter.hpp"
#include "rendering/resources/Shader.hpp"
#include <cstdint>
namespace Cry {
	class GraphicsContext;

	struct PipelineDesc {
		Shader Fragment;
		Shader Vertex;
		SDL_GPUPrimitiveType Topology = SDL_GPUPrimitiveType::SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
		SDL_GPUDepthStencilState Depth = {};
		std::uint32_t Pitch;
	};
	class GraphicsPipeline {
	public:
		GraphicsPipeline(const PipelineDesc& desc, RefCounter<GraphicsContext> contextPtr = nullptr);
		virtual ~GraphicsPipeline();

		RefCounter<SDL_GPUGraphicsPipeline> GetPipelinePtr() const;
	private:
		RefCounter<GraphicsContext> mGraphicsContextPtr = nullptr;
		RefCounter<SDL_GPUDevice> mGpuDevicePtr = nullptr;
		RefCounter<SDL_GPUGraphicsPipeline> mPipelinePtr = nullptr;
	};
}