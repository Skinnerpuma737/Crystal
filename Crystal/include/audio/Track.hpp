#pragma once

#include "SDL3/SDL_error.h"
#include "SDL3/SDL_properties.h"
#include "SDL3_mixer/SDL_mixer.h"
#include "generic/Resource.hpp"
#include "io/Stream.hpp"
#include "audio/AudioBuffer.hpp"
#include <exception>
#include <iostream>
namespace Cry {
	class Track {
	public:
		Track() = default;
		void Play() {
			SDL_PropertiesID props;
			//SDL_SetNumberProperty(props, MIX_PROP_PLAY_MAX_FRAME_NUMBER, -1);
			if (!MIX_PlayTrack(mTrack, props)) {
				std::cout << SDL_GetError() << std::endl;
				throw;
			}
			MIX_SetTrackGain(mTrack, 0.1);
		}
		void Pause();
		
		void SetVolume(const float& volume);
		float GetVolume();

		void SetLooping(const bool& looping);


		MIX_Track* get() {
			return mTrack.Get();
		}
	private:
		friend class Mixer;
		Track(const Resource<MIX_Track>& track, const AudioBuffer& buffer) : mBuffer(buffer) {
			mTrack = track;
		}
		Resource<MIX_Track> mTrack;
		AudioBuffer mBuffer;
	};
}
