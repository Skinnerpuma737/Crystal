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
	};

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
	class AssetHandle final {
	public:
		T& operator *() {
			return Content::GetAsset<T>(mHandle);
		}

		AssetHandle(AssetHandle<T>& other) {
			mHandle = other.mHandle;
			mReferenceCounter = other.mReferenceCounter;
			if (mHandle)
				(*mReferenceCounter)++;
		}

		AssetHandle(const AssetHandle<T>& other) {
			mHandle = other.mHandle;
			mReferenceCounter = other.mReferenceCounter;
			if (mHandle)
				(*mReferenceCounter)++;
		}

		~AssetHandle() {
			if (!mReferenceCounter)
				return;
			(*mReferenceCounter)--;
			mReferenceCounter = nullptr;
		}

		void operator=(AssetHandle<T> rhs) {
			if (mHandle == rhs.mHandle)
				return;

			if (mHandle && mReferenceCounter) {
				(*mReferenceCounter)--;
				mReferenceCounter = nullptr;
			}

			mHandle = rhs.mHandle;
			if (mHandle) {
				mReferenceCounter = rhs.mReferenceCounter;
				(*mReferenceCounter)++;
			}
		}

	private:
		friend class Content;
		AssetHandle(const std::size_t& handle, std::uint32_t* referenceCounter);

		std::size_t mHandle;
		std::uint32_t* mReferenceCounter;
	};

	class Content {
	public:

		template<typename T>
		inline static AssetHandle<T> Load(std::string path) {

		}


	private:
		template<typename T>
		friend class AssetHandle;

		template<typename T>
		inline static T& GetAsset(const std::size_t& handle) {

		}

		struct LoadedAssetInfo {
			std::type_info OutputType;
			std::uint32_t* ReferenceCounter;
			std::shared_ptr<void> LoadedAsset;
		};

		std::map<std::size_t, LoadedAssetInfo> mLoadedAssets;
		std::vector<std::unique_ptr<IContentHandler>> mContentHandlers;
	};
}
