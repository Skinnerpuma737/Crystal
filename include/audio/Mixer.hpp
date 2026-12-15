#pragma once

#include "audio/AudioBuffer.hpp"
#include "audio/Track.hpp"
#include "generic/RefCounter.hpp"
#include "io/Stream.hpp"

#include <SDL3_mixer/SDL_mixer.h>
#include <cstdint>
#include <vector>

namespace Cry {
	class AudioClip;

	class Mixer {
	public:
		Mixer();
		virtual ~Mixer() = default;
		static Track CreateTrack(
			const AudioClip& clip,
			const bool& stream = false);
		static void Update();

	private:
		Track CreateTrackInternal(
			const AudioClip& clip,
			const bool& stream);
		void UpdateInternal();

		MIX_Mixer* mMixer{ nullptr };
		std::vector<AudioBuffer*> mBuffers{};

		unsigned char* mReadBuffer{ nullptr };
		unsigned char* mDecoderBuffer{ nullptr };

		std::int64_t mBytesRead{0};
		int mBytesDecoded{0};

		inline static Mixer* sMixer{ nullptr };
	};
} // namespace Cry
