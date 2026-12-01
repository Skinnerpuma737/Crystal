#pragma once
#include "Content.hpp"

namespace Cry {
	class ShaderHandler : public IContentHandler {
	public:
		struct Info {
			std::uint8_t  Type                = 0;
			std::uint32_t SamplerCount        = 0;
			std::uint32_t StorageBufferCount  = 0;
			std::uint32_t StorageTextureCount = 0;
			std::uint32_t UniformBufferCount  = 0;
		};

		ShaderHandler();

		virtual bool HandlerMatchesFiletype(
			const std::string& ext) override;
		virtual void PackageFile(
			Stream&            input,
			Stream&            output,
			const std::string& ext) override;

		virtual void* LoadAsset(
			Stream&             input,
			const std::int64_t& size) override;
		virtual void ReleaseAsset(
			void* asset) override;
	};
} // namespace Cry
