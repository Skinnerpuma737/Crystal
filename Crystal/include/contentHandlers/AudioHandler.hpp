#pragma once
#include "Content.hpp"

namespace Cry {
	class AudioHandler : public IContentHandler {
	public:
		AudioHandler();

		virtual bool HandlerMatchesFiletype(
			const std::string& ext) override;
		virtual void PackageFile(
			Stream& input,
			Stream& output,
			const std::string& ext) override;

		virtual void* LoadAsset(
			Stream& input,
			const std::int64_t& size,
			const std::string& source) override;
		virtual void ReleaseAsset(
			void* asset) override;
	};
} // namespace Cry
