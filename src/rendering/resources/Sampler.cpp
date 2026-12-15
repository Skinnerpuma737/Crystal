#include "rendering/resources/Sampler.hpp"

#include "SDL3/SDL_gpu.h"
#include "generic/Logger.hpp"
#include "generic/RefCounter.hpp"
#include "generic/Resource.hpp"
#include "rendering/GraphicsContext.hpp"

using namespace Cry;

Sampler::Sampler(
	const SamplerDesc& desc) {
	RefCounted<SDL_GPUDevice> gpuDevice = GraphicsContext::GetGraphicsContextPtr()->GetGpuDevicePtr();

	SDL_GPUSamplerCreateInfo samplerCI{
		.min_filter = static_cast<SDL_GPUFilter>(desc.MinificationFilter),
		.mag_filter = static_cast<SDL_GPUFilter>(desc.MagnificationFilter),
		.mipmap_mode = static_cast<SDL_GPUSamplerMipmapMode>(desc.MipMapFilter),
		.address_mode_u = static_cast<SDL_GPUSamplerAddressMode>(desc.SamplerModeU),
		.address_mode_v = static_cast<SDL_GPUSamplerAddressMode>(desc.SamplerModeV),
		.address_mode_w = static_cast<SDL_GPUSamplerAddressMode>(desc.SamplerModeW),
		.mip_lod_bias = desc.MipLodBias,
		.max_anisotropy = desc.MaxAnisotropy,
		.compare_op = desc.CompareOp,
		.min_lod = desc.MinLod,
		.max_lod = desc.MaxLod,
		.enable_anisotropy = desc.Anisotropy,
		.enable_compare = desc.Compare,
		.padding1 = desc.Padding1,
		.padding2 = desc.Padding2,
	};

	mSamplerPtr = Resource<SDL_GPUSampler>(SDL_CreateGPUSampler(gpuDevice, &samplerCI),
										   [device = gpuDevice](RefCounted<SDL_GPUSampler> type) mutable {
											   Logger::Log("Deallocating Sampler");
											   SDL_WaitForGPUIdle(device);
											   SDL_ReleaseGPUSampler(device, type);
										   });
}

Resource<SDL_GPUSampler> Sampler::GetSamplerPtr() {
	return mSamplerPtr;
}
