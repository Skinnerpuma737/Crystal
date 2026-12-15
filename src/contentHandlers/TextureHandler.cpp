#include "contentHandlers/TextureHandler.hpp"
#include "Content.hpp"
#include "rendering/resources/Texture.hpp"

using namespace Cry;

TextureHandler::TextureHandler() : IContentHandler(0, typeid(Texture)) {}

bool TextureHandler::HandlerMatchesFiletype(const std::string &ext) {
	return ext == ".png";
}

void TextureHandler::PackageFile(Stream &input, Stream &output, const std::string& ext) {
	char buffer[512];
	std::size_t readSize;
	while((readSize = input.Read(buffer, 512)),readSize > 0) {
		output.Write(buffer, readSize);
	}
}

void* TextureHandler::LoadAsset(Stream &input, const std::int64_t &size, const std::string& source) {
	std::uint8_t* buffer = new std::uint8_t[size];
	input.Read(buffer, size);
	Stream stream = Stream(buffer,size);
	Texture* texture = new Texture(stream);
	delete[] buffer;
	return texture;
}

void TextureHandler::ReleaseAsset(void* asset) {
	Texture* texture = static_cast<Texture*>(asset);
	delete texture;
}
