#pragma once

#include "SDL3/SDL_gpu.h"
#include "generic/Resource.hpp"

#include <cstdint>

namespace Cry {
	enum class SamplerMode {
		Repeat = SDL_GPU_SAMPLERADDRESSMODE_REPEAT,
		Mirror = SDL_GPU_SAMPLERADDRESSMODE_MIRRORED_REPEAT,
		Clamp  = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE,
	};

	enum class MipFilter {
		Nearest = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST,
		Linear  = SDL_GPU_SAMPLERMIPMAPMODE_LINEAR,
	};

	enum class TextureFilter {
		Nearest = SDL_GPU_FILTER_NEAREST,
		Linear  = SDL_GPU_FILTER_LINEAR,
	};

	struct SamplerDesc {
		TextureFilter    MinificationFilter  = TextureFilter::Nearest;
		TextureFilter    MagnificationFilter = TextureFilter::Nearest;
		MipFilter        MipMapFilter        = MipFilter::Nearest;
		SamplerMode      SamplerModeU        = SamplerMode::Clamp;
		SamplerMode      SamplerModeV        = SamplerMode::Clamp;
		SamplerMode      SamplerModeW        = SamplerMode::Clamp;
		float            MipLodBias          = 0;
		float            MaxAnisotropy       = 1;
		SDL_GPUCompareOp CompareOp           = SDL_GPU_COMPAREOP_ALWAYS;
		float            MinLod              = 0;
		float            MaxLod              = 1;
		bool             Anisotropy          = false;
		bool             Compare             = false;

		std::uint8_t     Padding1            = 0;
		std::uint8_t     Padding2            = 0;
	};

	class Sampler {
	public:
		Sampler(
			const SamplerDesc& desc);

		Resource<SDL_GPUSampler> GetSamplerPtr();

	private:
		Resource<SDL_GPUSampler> mSamplerPtr = nullptr;
	};
} // namespace Cry
