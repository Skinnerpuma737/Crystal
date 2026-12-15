#include "rendering/resources/Buffer.hpp"

#include "generic/Logger.hpp"
#include "generic/RefCounter.hpp"
#include "rendering/GraphicsContext.hpp"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_stdinc.h>

using namespace Cry;

Buffer::Buffer(
	const std::uint32_t& size,
	BufferType type,
	RefCounted<GraphicsContext> contextPtr) {
	mGraphicsContextPtr = contextPtr;
	if (!contextPtr) {
		mGraphicsContextPtr = GraphicsContext::GetGraphicsContextPtr();
	}

	mGpuDevicePtr = mGraphicsContextPtr->GetGpuDevicePtr();

	SDL_GPUBufferCreateInfo info{
		.usage = static_cast<SDL_GPUBufferUsageFlags>(type),
		.size = size,
	};

	mBufferPtr = Resource<SDL_GPUBuffer>(SDL_CreateGPUBuffer(mGpuDevicePtr, &info),
										 [device = mGpuDevicePtr](RefCounted<SDL_GPUBuffer> type) mutable {
											 Logger::Log("Deallocating Buffer");
											 SDL_WaitForGPUIdle(device);
											 SDL_ReleaseGPUBuffer(device, type);
										 });
	if (!mBufferPtr) {
		Logger::LogError(SDL_GetError());
	}

	mSubAllocatorPtr = std::make_shared<SubAllocator>(size);
}

Buffer::~Buffer() {}

Resource<SDL_GPUBuffer> Buffer::GetBufferPtr() {
	return mBufferPtr;
}

void Buffer::CopyData(
	void* data,
	const std::uint32_t& size,
	const std::uint32_t& offset,
	const bool& cycle) {
	SDL_GPUTransferBufferCreateInfo transferInfo{
		.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD,
		.size = size,
	};

	SDL_GPUTransferBuffer* buffer = SDL_CreateGPUTransferBuffer(mGpuDevicePtr, &transferInfo);

	void* mappedBuffer = SDL_MapGPUTransferBuffer(mGpuDevicePtr, buffer, false);
	SDL_memcpy(mappedBuffer, data, size);
	SDL_UnmapGPUTransferBuffer(mGpuDevicePtr, buffer);

	SDL_GPUCommandBuffer* commandBuffer = mGraphicsContextPtr->GetCommandBuffer();
	SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(commandBuffer);

	SDL_GPUTransferBufferLocation location{
		.transfer_buffer = buffer,
		.offset = 0,
	};

	SDL_GPUBufferRegion region{
		.buffer = mBufferPtr,
		.offset = offset,
		.size = size,
	};

	SDL_UploadToGPUBuffer(copyPass, &location, &region, cycle);
	SDL_EndGPUCopyPass(copyPass);
	SDL_GPUFence* fence[] = { SDL_SubmitGPUCommandBufferAndAcquireFence(commandBuffer) };

	SDL_WaitForGPUFences(mGpuDevicePtr, true, fence, 1U);
	SDL_ReleaseGPUFence(mGpuDevicePtr, fence[0]);

	SDL_ReleaseGPUTransferBuffer(mGpuDevicePtr, buffer);
}

std::size_t Buffer::CopyData(
	void* data,
	const std::uint32_t& size,
	const bool& cycle) {
	std::uint32_t offset = static_cast<std::uint32_t>(mSubAllocatorPtr->GetOffset(static_cast<std::size_t>(size)));
	CopyData(data, size, offset);
	return offset;
}

void Buffer::FreeRegion(
	const std::size_t& offset) {
	mSubAllocatorPtr->FreeRegion(offset);
}
