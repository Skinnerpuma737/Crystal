#pragma once

#include "io/Stream.hpp"
#include <cstdint>
#include <string>
#include <memory>
#include <map>
#include <vector>
#include <typeindex>
namespace Cry {

	using AssetType = std::uint32_t;


	class IContentHandler {
	public:
		IContentHandler(const AssetType& type, const std::type_index& outputType);
		//virtual ~IContentHandler();
		const AssetType& GetAssetType();
		const std::type_index& GetOutputType();



		virtual bool HandlerMatchesFiletype(const std::string& ext) = 0;
		virtual void PackageFile(Stream& input, Stream& output) = 0;

		virtual std::shared_ptr<void> LoadAsset(Stream& input) = 0;
	private:
		std::type_index mOutputType;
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
		AssetHandle(const std::size_t& handle, std::uint32_t* referenceCounter) {
			mHandle = handle;
			mReferenceCounter = referenceCounter;

			if (mHandle) {
				(*mReferenceCounter)++;
			}
		}

		std::size_t mHandle;
		std::uint32_t* mReferenceCounter;
	};

	class Content {
	public:

		static void CreatePackage(const std::string& path, const std::string& out);
		static void LoadPackageIndex(const std::string& path);

		template<typename T>
		inline static AssetHandle<T> Load(const std::string& path, const std::size_t& package = 0) {
			return sContentPtr->LoadInternal(path, package);

		}



	private:
		template<typename T>
		friend class AssetHandle;

		template<typename T>
		inline static T& GetAsset(const std::size_t& handle) {

		}

		template<typename T>
		inline AssetHandle<T> LoadInternal(const std::string& path, const std::size_t& package) {
			if (package >= mNameToHandle.size()) {
				return AssetHandle<T>(0, nullptr);
			}

			const auto& nameIt = mNameToHandle[package].find(path);
			if (nameIt != mNameToHandle[package].end()) {
				const auto& handleIt = mLoadedAssets.find(nameIt->second);
				if (handleIt != mLoadedAssets.end()) {
					if (!MatchCast<T>(handleIt->second.OutputType))
						return AssetHandle<T>(0, nullptr);
					return AssetHandle<T>(handleIt->first, handleIt->second.ReferenceCounter);
				}
			}
		}

		template<typename T>
		inline bool MatchCast(std::type_index output) {
			return std::type_index(typeid(T)) == output;
		}


		struct LoadedAssetInfo {
			std::type_index OutputType;
			std::uint32_t* ReferenceCounter;
			std::shared_ptr<void> LoadedAsset;
		};

		std::vector<std::map<std::string, std::size_t>> mNameToHandle;
		std::map<std::size_t, LoadedAssetInfo> mLoadedAssets;
		std::vector<std::unique_ptr<IContentHandler>> mContentHandlers;

		static Content* sContentPtr;
	};
}
