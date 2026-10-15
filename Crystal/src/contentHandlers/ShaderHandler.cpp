#include "contentHandlers/ShaderHandler.hpp"
#include "Content.hpp"
#include "rendering/resources/Shader.hpp"

using namespace Cry;

ShaderHandler::ShaderHandler() : IContentHandler(1, typeid(Shader)) {}

bool ShaderHandler::HandlerMatchesFiletype(const std::string& ext) {
	return ext == ".fs" || ext == ".vs";
}

void ShaderHandler::PackageFile(Stream& input, Stream& output, const std::string& ext) {
	std::int8_t type = ext == ".fs";
	output.Write<std::int8_t>(&type);

	char buffer[512];
	std::size_t readSize;
	while ((readSize = input.Read(buffer, 512)), readSize > 0) {
		output.Write(buffer, readSize);
	}
}

void* ShaderHandler::LoadAsset(Stream& input, const std::int64_t& size) {
	std::int8_t& type = 0;
	input.Read<std::int8_t>(&type);

	std::uint8_t* buffer = new std::uint8_t[size - sizeof(std::int8_t)];
	input.Read(buffer, size);
	Stream stream = Stream(buffer, size);
	//Shader* shader = new Shader(stream,{})
	return nullptr;
}

void ShaderHandler::ReleaseAsset(void* asset) {
	Texture* texture = static_cast<Texture*>(asset);
	delete texture;
}
