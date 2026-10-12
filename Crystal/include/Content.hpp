#pragma once

#include "io/Stream.hpp"
#include <cstdint>
#include <string>
namespace Cry {

	using AssetType = std::uint32_t;


	class IContentHandler {
	public:
		IContentHandler(const AssetType& type);
		virtual ~IContentHandler();	
		const AssetType& GetAssetType();



		virtual bool HandlerMatchesFiletype(const std::string& ext) = 0;
		virtual void PackageFile(Stream& input, Stream& output) = 0;
	private:

		AssetType mAssetType;
	}

	class Content {

	}
}
