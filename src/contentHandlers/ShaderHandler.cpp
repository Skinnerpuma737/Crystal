#include "contentHandlers/ShaderHandler.hpp"
#include "Content.hpp"
#include "SDL3/SDL_error.h"
#include "generic/Logger.hpp"
#include "rendering/resources/Shader.hpp"
#include <SDL3_shadercross/SDL_shadercross.h>
#include <cstdint>
#include <cstdlib>
#include <ostream>
using namespace Cry;

ShaderHandler::ShaderHandler() : IContentHandler(1, typeid(Shader)) {}

bool ShaderHandler::HandlerMatchesFiletype(const std::string& ext) {
	return ext == ".fs" || ext == ".vs";
}

void ShaderHandler::PackageFile(Stream& input, Stream& output, const std::string& ext) {
	std::uint8_t type = ext == ".fs";
	char* hlsl = new char[input.GetSize() + 1];
	input.Read(hlsl,input.GetSize());
	hlsl[input.GetSize()] = 0;
	SDL_ShaderCross_HLSL_Info hlslci{
		.source = hlsl,
		.entrypoint = "main",
		.include_dir = nullptr,
		.defines = nullptr,
		.shader_stage = static_cast<SDL_ShaderCross_ShaderStage>(type),
	};

	std::size_t size = input.GetSize();
	std::uint8_t* spv = static_cast<std::uint8_t*>(SDL_ShaderCross_CompileSPIRVFromHLSL(&hlslci, &size));
	if (!spv) {
		Logger::LogError(SDL_GetError());
	}
	SDL_ShaderCross_GraphicsShaderMetadata* meta = SDL_ShaderCross_ReflectGraphicsSPIRV(spv, size, {});
	
	Info info {
		.Type = type,
		.SamplerCount = meta->resource_info.num_samplers,
		.StorageBufferCount = meta->resource_info.num_storage_buffers,
		.StorageTextureCount = meta->resource_info.num_storage_textures,
		.UniformBufferCount = meta->resource_info.num_uniform_buffers,
	};
	output.Write<Info>(&info);
	output.Write(spv, size);
	delete[] hlsl;
	SDL_free(spv);
	SDL_free(meta);
}

void* ShaderHandler::LoadAsset(Stream& input, const std::int64_t& size, const std::string& source) {
	
	Info info = {};
	input.Read<Info>(&info);

	char* buffer = new char[size - sizeof(Info)];
	input.Read(buffer, size - sizeof(Info));
	Stream stream = Stream(buffer, size - sizeof(Info));
	Shader* shader = new Shader(stream,{
			.Type = static_cast<ShaderType>(info.Type),
			.SamplerCount = info.SamplerCount,
			.StorageTextureCount = info.StorageTextureCount,
			.StorageBufferCount = info.StorageBufferCount,
			.UniformBufferCount = info.UniformBufferCount,
			});
	delete[] buffer;
	return shader;
}

void ShaderHandler::ReleaseAsset(void* asset) {
	Shader* shader = static_cast<Shader*>(asset);
	delete shader;
}
