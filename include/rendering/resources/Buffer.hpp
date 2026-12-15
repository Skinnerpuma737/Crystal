#pragma once
#include "generic/RefCounter.hpp"
#include "generic/Resource.hpp"
#include "generic/SubAllocator.hpp"

#include <SDL3/SDL_gpu.h>
#include <cstdint>
#include <memory>

namespace Cry {
	class GraphicsContext;

	enum class BufferType : std::uint32_t {
		Vertex       = SDL_GPU_BUFFERUSAGE_VERTEX,
		Index        = SDL_GPU_BUFFERUSAGE_INDEX,
		Indirect     = SDL_GPU_BUFFERUSAGE_INDIRECT,
		Uniform      = SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ,
		ComputeRead  = SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ,
		ComputeWrite = SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_WRITE,
	};

	inline BufferType operator |(
		BufferType lhs,
		BufferType rhs) {
		return static_cast<BufferType>(static_cast<std::uint32_t>(lhs) |
									   static_cast<std::uint32_t>(rhs));
	}

	/**
	 * @brief Wrapper class for SDL_GPUBuffer, will allocate a buffer
	 * and deallocate it once falling out of scope.
	 */
	class Buffer {
	public:
		/**
		 * @brief
		 * Constructor for buffer, will allocate a buffer
		 * @param size The size of the buffer to allocate in bytes
		 * @param type The type of data this buffer will be used for
		 */
		Buffer(
			const std::uint32_t&        size,
			BufferType                  type,
			RefCounted<GraphicsContext> contextPtr = nullptr);

		/**
		 * @brief
		 * Will deallocate the buffer if all references have fallen out of scope
		 */
		virtual ~Buffer();

		/**
		 * @brief
		 * Gets the internal handle to the SDL_GPUBuffer
		 * @returns A reference counter to SDL_GPUBuffer
		 */
		Resource<SDL_GPUBuffer> GetBufferPtr();

		/**
		 * @brief
		 * Copies data into the buffer
		 * @param data Pointer to the data to copy
		 * @param size Size of the data to copy
		 * @param offset Offset in the buffer to copy the data to
		 * @param cycle TODO
		 */
		void                    CopyData(
			void*                data,
			const std::uint32_t& size,
			const std::uint32_t& offset,
			const bool&          cycle = true);

		/**
		 * @brief
		 * Finds a location in the buffer to copy the data to then returns the
		 * offset
		 * @param data Pointer to the data to copy
		 * @param size Size of the data to copy
		 * @param cycle TODO
		 * @returns The offset that the data was placed in the buffer at
		 */
		std::size_t CopyData(
			void*                data,
			const std::uint32_t& size,
			const bool&          cycle = true);

		/**
		 * @brief
		 * Frees an allocated region in the buffer
		 * @param offset Offset of the allocated block in the buffer to free up
		 */
		void FreeRegion(
			const std::size_t& offset);

	private:
		Resource<SDL_GPUBuffer>       mBufferPtr          = nullptr;
		RefCounted<GraphicsContext>   mGraphicsContextPtr = nullptr;
		RefCounted<SDL_GPUDevice>     mGpuDevicePtr       = nullptr;

		std::shared_ptr<SubAllocator> mSubAllocatorPtr    = nullptr;
	};
} // namespace Cry
