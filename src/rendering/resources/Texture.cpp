#include "rendering/resources/Texture.hpp"

#include "SDL3/SDL_gpu.h"
#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_stdinc.h"
#include "SDL3/SDL_surface.h"
#include "generic/Logger.hpp"
#include "generic/Resource.hpp"
#include "rendering/GraphicsContext.hpp"

#include <SDL3_image/SDL_image.h>
#include <cstdint>

using namespace Cry;

Texture::Texture(
	Stream& image,
	const std::string& name) {
	mGraphicsContextPtr = GraphicsContext::GetGraphicsContextPtr();
	mGpuDevicePtr = mGraphicsContextPtr->GetGpuDevicePtr();

	constexpr std::uint32_t bytesPerPixel = 4U;

	SDL_Surface* surface = IMG_Load_IO(image.GetStreamPtr(), false);

	if (surface->format != SDL_PIXELFORMAT_ABGR8888) {
		SDL_Surface* conSurface = SDL_ConvertSurface(surface, SDL_PIXELFORMAT_ABGR8888);
		SDL_DestroySurface(surface);
		surface = conSurface;
	}

	SDL_GPUTextureCreateInfo textureCI{
		.type = SDL_GPU_TEXTURETYPE_2D,
		.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
		.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER,
		.width = static_cast<std::uint32_t>(surface->w),
		.height = static_cast<std::uint32_t>(surface->h),
		.layer_count_or_depth = 1,
		.num_levels = 1,
	};
	mWidth = surface->w;
	mHeight = surface->h;

	mGpuTexturePtr = Resource<SDL_GPUTexture>(SDL_CreateGPUTexture(mGpuDevicePtr, &textureCI),
											  [device = mGpuDevicePtr](RefCounted<SDL_GPUTexture> type) mutable {
												  Logger::Log("Deallocating Texture");
												  SDL_WaitForGPUIdle(device);
												  SDL_ReleaseGPUTexture(device, type);
											  });

	SDL_SetGPUTextureName(mGpuDevicePtr, mGpuTexturePtr, name.c_str());

	SDL_GPUTransferBufferCreateInfo transferCI{
		.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD,
		.size = textureCI.width * textureCI.height * bytesPerPixel,
	};

	SDL_GPUTransferBuffer* buffer = SDL_CreateGPUTransferBuffer(mGpuDevicePtr, &transferCI);

	void* mappedBuffer = SDL_MapGPUTransferBuffer(mGpuDevicePtr, buffer, false);
	SDL_memcpy(mappedBuffer, surface->pixels, textureCI.width * textureCI.height * bytesPerPixel);
	SDL_UnmapGPUTransferBuffer(mGpuDevicePtr, buffer);

	SDL_GPUCommandBuffer* commandBuffer = mGraphicsContextPtr->GetCommandBuffer();
	SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(commandBuffer);

	SDL_GPUTextureTransferInfo textureTransferInfo{
		.transfer_buffer = buffer,
		.offset = 0,
	};

	SDL_GPUTextureRegion textureRegion{
		.texture = mGpuTexturePtr,
		.w = textureCI.width,
		.h = textureCI.height,
		.d = 1,
	};

	SDL_UploadToGPUTexture(copyPass, &textureTransferInfo, &textureRegion, false);
	SDL_EndGPUCopyPass(copyPass);
	SDL_GPUFence* fence[] = { SDL_SubmitGPUCommandBufferAndAcquireFence(commandBuffer) };

	SDL_WaitForGPUFences(mGpuDevicePtr, true, fence, 1);
	SDL_ReleaseGPUFence(mGpuDevicePtr, fence[0]);
	SDL_ReleaseGPUTransferBuffer(mGpuDevicePtr, buffer);
	SDL_DestroySurface(surface);
}

const int& Texture::GetWidth() const {
	return mWidth;
}

const int& Texture::GetHeight() const {
	return mHeight;
}

Texture::~Texture() {}

Resource<SDL_GPUTexture> Texture::GetTexturePtr() {
	return mGpuTexturePtr;
}
