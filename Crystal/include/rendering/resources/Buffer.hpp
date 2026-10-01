#pragma once
#include <SDL3/SDL_gpu.h>
#include <cstdint>
#include <memory>

#include "generic/RefCounter.hpp"
#include "generic/SubAllocator.hpp"

namespace Cry {
	class GraphicsContext;
	
	enum class BufferType : std::uint32_t {
		Vertex = SDL_GPU_BUFFERUSAGE_VERTEX,
		Index = SDL_GPU_BUFFERUSAGE_INDEX,
		Indirect = SDL_GPU_BUFFERUSAGE_INDIRECT,
		Uniform = SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ,
		ComputeRead = SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ,
		ComputeWrite = SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_WRITE,
	};

	inline BufferType operator |(BufferType lhs, BufferType rhs) {
		return static_cast<BufferType>(static_cast<std::uint32_t>(lhs) | static_cast<std::uint32_t>(rhs));
	}
	
	class Buffer {
	public:
		

		Buffer(const std::uint32_t& size, BufferType type, RefCounter<GraphicsContext> contextPtr = nullptr);
		virtual ~Buffer();

		RefCounter<SDL_GPUBuffer> GetBufferPtr();


		void CopyData(void* data, const std::uint32_t& size, const std::uint32_t& offset, const bool& cycle = true);
		std::size_t CopyData(void* data, const std::uint32_t& size, const bool& cycle = true);
		void FreeRegion(const std::size_t& offset);

	private:
		RefCounter<SDL_GPUBuffer> mBufferPtr = nullptr;
		RefCounter<GraphicsContext> mGraphicsContextPtr = nullptr;
		RefCounter<SDL_GPUDevice> mGpuDevicePtr = nullptr;

		std::shared_ptr<SubAllocator> mSubAllocatorPtr = nullptr;
	};
}
