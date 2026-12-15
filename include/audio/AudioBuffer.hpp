#pragma once
#include "SDL3/SDL_audio.h"
#include "SDL3_mixer/SDL_mixer.h"
#include "io/Stream.hpp"

#include <cstdint>

namespace Cry {
	struct AudioBuffer {
		Stream Source;
		Stream AudioView;
		std::int64_t SourceSize{ 0 };
		std::int64_t SourceHeader{ 0 };
		std::int64_t SourceOffset{0};
		MIX_AudioDecoder* Decoder{nullptr};
		SDL_AudioSpec Spec{};
		SDL_AudioStream* AudioStream;
		unsigned char* ReadBuffer{nullptr};
		RefCounter RefCounter;
	};

} // namespace Cry
