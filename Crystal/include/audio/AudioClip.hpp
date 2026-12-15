#pragma once
#include "SDL3/SDL_iostream.h"
#include "io/Stream.hpp"
#include <SDL3_mixer/SDL_mixer.h>
#include <cstdint>
#include <string>
#include "audio/Track.hpp"
#include "audio/Mixer.hpp"
namespace Cry {
	class AudioClip {
	public:
		AudioClip(
			const std::string& source,
			const std::int64_t& offset,
			const std::int64_t& size) {
			mSource = source;
			mOffset = offset;
			mSize = size;
		}
		Track CreateTrack(const bool& stream = false) {
			return Mixer::CreateTrack(*this, stream);
		}
	private:
		friend class Mixer;
		std::string mSource;
		std::int64_t mHeader = 0;
		std::int64_t mOffset = 0;
		std::int64_t mSize = 0;
	};
} // namespace Cry
