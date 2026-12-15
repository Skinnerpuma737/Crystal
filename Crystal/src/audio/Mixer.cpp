#include "audio/Mixer.hpp"

#include "SDL3/SDL_audio.h"
#include "SDL3/SDL_error.h"
#include "SDL3_mixer/SDL_mixer.h"
#include "audio/AudioClip.hpp"
#include "generic/Resource.hpp"

#include <iostream>
using namespace Cry;

Mixer::Mixer() {
	if (!sMixer) {
		sMixer = this;
		SDL_Init(SDL_INIT_AUDIO);
		std::cout << "Init: " << SDL_GetError() << std::endl;
		if (!MIX_Init()) {
			throw;
		}
		mMixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
		MIX_SetMixerGain(mMixer, 1.0F);
		mReadBuffer = new unsigned char[1024 * 1024]{};
		mDecoderBuffer = new unsigned char[1024 * 1024]{};
		return;
	}
	delete this;
}

Track Mixer::CreateTrack(
	const AudioClip& clip,
	const bool& stream) {
	return sMixer->CreateTrackInternal(clip, stream);
}

void Mixer::Update() {
	return sMixer->UpdateInternal();
}

Track Mixer::CreateTrackInternal(
	const AudioClip& clip,
	const bool& stream) {
	Stream source = Stream(clip.mSource, Stream::Mode::Read, true);
	source.Seek(clip.mOffset);
	unsigned char* buffer = nullptr;
	std::size_t bufferSize = 1024 * 1024;

	if (!stream) {
		buffer = new unsigned char[clip.mSize];
		source.Read(buffer, clip.mSize);
		Stream mem = Stream(buffer, clip.mSize);
		MIX_Audio* audio = MIX_LoadAudio_IO(mMixer, mem.GetStreamPtr(), false, false);
		Resource<MIX_Track> trackHandle = Resource<MIX_Track>(
			MIX_CreateTrack(mMixer), [](RefCounted<MIX_Track> resource) { MIX_DestroyTrack(resource); });
		MIX_SetTrackAudio(trackHandle, audio);
		return Track(trackHandle, {});
	}
	// SDL_AudioSpec spec;
	// spec.channels = 2;
	// spec.freq = 44100;
	// spec.format = SDL_AudioFormat::SDL_AUDIO_S16LE;
	// SDL_AudioStream* audioStream = SDL_CreateAudioStream(&spec, nullptr);
	AudioBuffer* audioBuffer = new AudioBuffer{
		.Source = source,
		.SourceSize = clip.mSize,
		.SourceHeader = clip.mHeader,
		.SourceOffset = clip.mOffset,
	};
	// source.Seek(1);
	mBytesRead = clip.mSize < 1024 * 1024 ? clip.mSize : 1024 * 1024;
	mBytesRead = source.Read(mReadBuffer, mBytesRead);
	Stream audioView = Stream(mReadBuffer, mBytesRead);
	MIX_AudioDecoder* decoder = MIX_CreateAudioDecoder_IO(audioView.GetStreamPtr(), false, 0);
	SDL_AudioSpec spec;
	MIX_GetAudioDecoderFormat(decoder, &spec);
	// spec.format = SDL_AUDIO_S1;
	SDL_AudioStream* audioStream = SDL_CreateAudioStream(&spec, nullptr);

	audioBuffer->Decoder = decoder;
	audioBuffer->Spec = spec;
	audioBuffer->AudioStream = audioStream;
	audioBuffer->AudioView = audioView;

	mBytesDecoded = MIX_DecodeAudio(decoder, mDecoderBuffer, 1024 * 1024, &spec);
	for (int i = 0; i < 255; i++) {
		std::cout << static_cast<int>(mDecoderBuffer[i]) << std::endl;
	}
	std::cout << "ERROR: " << SDL_GetError() << std::endl;
	/*SDL_SetAudioStreamPutCallback(
		audioStream,
		[](void* user, SDL_AudioStream* as, int additional, int total) {
			AudioBuffer buffer = *static_cast<AudioBuffer*>(user);

			std::int64_t offset = buffer.Source.GetOffset();
			if (offset + total > buffer.Source.GetSize()) {
				std::int64_t remainder = (offset + total) - buffer.Source.GetSize();
				buffer.Source.Read(buffer.ReadBuffer, total - remainder);
				SDL_PutAudioStreamData(as, buffer.ReadBuffer, total - remainder);
				buffer.Source.Seek(buffer.SourceHeader);
				buffer.Source.Read(buffer.ReadBuffer, remainder);
				SDL_PutAudioStreamData(as,buffer.ReadBuffer,remainder);
				return;
			}
			buffer.Source.Read(buffer.ReadBuffer,total);
			SDL_PutAudioStreamData(as,buffer.ReadBuffer,total);
		},
		audioBuffer);*/

	mBuffers.push_back(audioBuffer);

	Resource<MIX_Track> trackHandle = Resource<MIX_Track>(
		MIX_CreateTrack(mMixer), [](RefCounted<MIX_Track> resource) { MIX_DestroyTrack(resource); });
	MIX_SetTrackAudioStream(trackHandle, audioStream);
	// buffer = new unsigned char[1024*1024];
	// source.Read(buffer, 1024*1024);
	// Stream mem = Stream(buffer, 1024*1024);
	// MIX_AudioDecoder* decoder = MIX_CreateAudioDecoder_IO(mem.GetStreamPtr(), false, 0);
	// SDL_AudioSpec tmp;
	// MIX_GetAudioDecoderFormat(decoder, &tmp);
	// MIX_DecodeAudio(decoder, audioBuffer->ReadBuffer, 1024*1024, &tmp);
	SDL_PutAudioStreamData(audioStream, mDecoderBuffer, mBytesDecoded);
	// MIX_PauseTrack(trackHandle);

	return Track(trackHandle, *audioBuffer);
}

void Mixer::UpdateInternal() {
	MIX_LockMixer(mMixer);
	constexpr int AMOUNT = 1024 * 1024;
	constexpr int CHUNK = 1024 * 1024;
	for (auto& buffer : mBuffers) {
		// std::cout << SDL_GetAudioStreamQueued(buffer->AudioStream) << std::endl;
		if (SDL_GetAudioStreamQueued(buffer->AudioStream) < AMOUNT) {
			mBytesDecoded = MIX_DecodeAudio(buffer->Decoder, mDecoderBuffer, CHUNK, &buffer->Spec);
			if (mBytesDecoded > 0) {
				SDL_PutAudioStreamData(buffer->AudioStream, mDecoderBuffer, mBytesDecoded);
				continue;
			}

			std::int64_t offset = buffer->Source.GetOffset() - buffer->SourceOffset;
			if (offset + CHUNK > buffer->SourceSize) {
				std::int64_t remainder = (offset + CHUNK) % buffer->SourceSize;
				mBytesRead = buffer->Source.Read(mReadBuffer, CHUNK - remainder);
				for (int i = mBytesRead; i < CHUNK; i++) {
					mReadBuffer[i] = 0;
				}
				buffer->Source.Seek(-buffer->SourceSize, Stream::Whence::Current);

				std::int64_t intro{ 0 };
				std::int64_t current{ 0 };

				buffer->AudioView.Seek(0);
				while ((intro - current) > CHUNK) {
					mBytesDecoded = MIX_DecodeAudio(buffer->Decoder, mDecoderBuffer, CHUNK, &buffer->Spec);
					if (mBytesDecoded) {
						current += mBytesDecoded / SDL_AUDIO_FRAMESIZE(buffer->Spec);
						continue;
					}

				}
			} else {
				mBytesRead = buffer->Source.Read(mReadBuffer, CHUNK);
			}
			// buffer->AudioView = Stream(mReadBuffer, mBytesRead);

			buffer->AudioView.Seek(0);
			mBytesDecoded = MIX_DecodeAudio(buffer->Decoder, mDecoderBuffer, CHUNK, &buffer->Spec);
			SDL_PutAudioStreamData(buffer->AudioStream, mDecoderBuffer, mBytesDecoded);
		}
	}
	MIX_UnlockMixer(mMixer);
}
