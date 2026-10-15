#pragma once
#include "Content.hpp"

namespace Cry {
	class ShaderHandler : public IContentHandler {
	public:
		ShaderHandler();

		virtual bool HandlerMatchesFiletype(const std::string& ext) override;
		virtual void PackageFile(Stream& input, Stream& output, const std::string& ext) override;

		virtual void* LoadAsset(Stream& input, const std::int64_t& size) override;
		virtual void ReleaseAsset(void* asset) override;
	};
}