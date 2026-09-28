#pragma once
#include <SDL3/SDL_Gpu.h>
#include <cstdint>
#include <memory>

#include "generic/RefCounter.hpp"
#include "generic/SubAllocator.hpp"

namespace Cry {
	class GraphicsContext;
	
	class Buffer {
	public:
		Buffer(const std::uint32_t& size, SDL_GPUBufferUsageFlags type, RefCounter<GraphicsContext> contextPtr = nullptr);
		virtual ~Buffer();

		RefCounter<SDL_GPUBuffer> GetBufferPtr();


		void CopyData(void* data, const std::uint32_t& size, const std::uint32_t& offset = 0, const bool& cycle = true);
		std::size_t CopyData(void* data, const std::uint32_t& size, const bool& cycle = true);
		void FreeRegion(const std::size_t& offset);

	private:
		RefCounter<SDL_GPUBuffer> mBufferPtr = nullptr;
		RefCounter<GraphicsContext> mGraphicsContextPtr = nullptr;
		RefCounter<SDL_GPUDevice> mGpuDevicePtr = nullptr;

		std::shared_ptr<SubAllocator> mSubAllocatorPtr = nullptr;
	};
}