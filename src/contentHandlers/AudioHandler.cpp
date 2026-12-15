#include "contentHandlers/AudioHandler.hpp"
#include "audio/AudioClip.hpp"
#include <cstdint>
#include <map>
#include <typeindex>

using namespace Cry;

AudioHandler::AudioHandler() : IContentHandler(3, std::type_index(typeid(AudioClip))) {

}

bool AudioHandler::HandlerMatchesFiletype(const std::string &ext) {
	return ext == ".ogg" || ext == ".mp3";
}

void AudioHandler::PackageFile(Stream &input, Stream &output, const std::string &ext) {
	std::map<std::string, std::uint8_t> map{
		{".wav", 0u},
		{".ogg", 1u},
		{".mp3", 2u},
	};
	std::uint8_t type = map[ext];
	output.Write(&type);

	char buffer[512];
	std::size_t readSize;
	while((readSize = input.Read(buffer, 512)),readSize > 0) {
		output.Write(buffer, readSize);
	}
}

void* AudioHandler::LoadAsset(Stream &input, const std::int64_t &size, const std::string &source) {
	input.Seek(sizeof(std::uint8_t), Stream::Whence::Current);
	AudioClip* clip = new AudioClip(source, input.GetOffset(), size - sizeof(std::uint8_t));
	return clip;
}

void AudioHandler::ReleaseAsset(void *asset) {
	delete static_cast<AudioClip*>(asset);
}
