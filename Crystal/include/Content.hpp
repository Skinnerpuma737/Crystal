#pragma once

#include "io/Stream.hpp"
#include <cstdint>
#include <string>
#include <memory>
#include <map>
#include <vector>
namespace Cry {

	using AssetType = std::uint32_t;


	class IContentHandler {
	public:
		IContentHandler(const AssetType& type, const std::type_info& outputType);
		virtual ~IContentHandler();	
		const AssetType& GetAssetType();
		const std::type_info& GetOutputType();



		virtual bool HandlerMatchesFiletype(const std::string& ext) = 0;
		virtual void PackageFile(Stream& input, Stream& output) = 0;

		virtual std::shared_ptr<void> LoadAsset(Stream& input) = 0;
	private:
		std::type_info mOutputType;
		AssetType mAssetType;
	}

	struct Asset {
		AssetType Type;
		std::int64_t Offset = 0;
		std::int64_t Size = 0;
	};

	struct PackageInfo {
		std::map<std::string, std::size_t> HandleMap;
		std::vector<Asset> AssetIndex;
		std::size_t IndexCount = 0;
	};

	template<typename T>
	class AssetHandle {
	public:
		AssetHandler() = default;
		T& operator *() {
			return Content::GetAsset<T>(mHandle);
		}
	private:
		std::size_t mHandle;
	};

	class Content {
	public:
		
		template<typename T>
		inline static AssetHandle<T> Load(std::string path) {

		}

		
	private:
		friend AssetHandle;
		template<typename T>
		inline static T& GetAsset(const std::size_t& handle) {
			
		}

		std::vector<std::unique_ptr<IContentHandler>> mContentHandlers;
	}
}
