#pragma once

#include "io/Stream.hpp"
#include <cstdint>
#include <stdexcept>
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
		virtual ~IContentHandler() = default;
		const AssetType& GetAssetType();
		const std::type_index& GetOutputType();



		virtual bool HandlerMatchesFiletype(const std::string& ext) = 0;
		virtual void PackageFile(Stream& input, Stream& output, const std::string& ext) = 0;

		virtual void* LoadAsset(Stream& input, const std::int64_t& size) = 0;
		virtual void ReleaseAsset(void* asset) = 0; 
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
		std::string Path;
		std::map<std::string, std::size_t> HandleMap;
		std::vector<Asset> AssetIndex;
	};

	template<typename T>
	class AssetHandle final {
	public:
		AssetHandle() {
			mHandle = 0;
			mReferenceCounter = nullptr;
		}

		T& operator *();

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

		bool operator ==(AssetHandle<T> rhs) {
			return mHandle == rhs.mHandle;
		}

		operator const std::size_t() const {
			return mHandle;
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

		std::size_t mHandle = 0;
		std::uint32_t* mReferenceCounter = nullptr;
	};

	class Content {
	public:
		Content();
		virtual ~Content();
		
		static void CreatePackage(const std::string& path, const std::string& out);
		static void LoadPackageIndex(const std::string& path);
		static void RegisterContentHandler(std::unique_ptr<IContentHandler> handler);
		static void Release();

		template<typename T>
		inline static AssetHandle<T> Load(const std::string& path, const std::size_t& package = 0) {
			return sContentPtr->LoadInternal<T>(path, package);

		}
	private:
		template<typename T>
		friend class AssetHandle;

		template<typename T>
		inline static T& GetAsset(const std::size_t& handle) {
			return sContentPtr->GetAssetInternal<T>(handle);
		}

		template<typename T>
		inline T& GetAssetInternal(const std::size_t& handle) {
			if (!handle) {
				throw std::runtime_error("Attempt to dereference a null AssetHandle");
			}

			const auto& it = mLoadedAssets.find(handle);
			if (it == mLoadedAssets.end()) {
				throw std::runtime_error("Invalid handle");
			}

			LoadedAssetInfo& info = it->second;

			if (!MatchCast<T>(info.OutputType)) {
				throw std::runtime_error("Asset type does not match.");
			}

			return *static_cast<T*>(info.LoadedAsset);
		}

		template<typename T>
		inline AssetHandle<T> LoadInternal(const std::string& path, const std::size_t& package) {
			if (package >= mNameToHandle.size() || package >= mPackageIndexes.size()) {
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

			const PackageInfo& pkgInfo = mPackageIndexes[package];
			const auto& pkgIt = pkgInfo.HandleMap.find(path);
			if (pkgIt == pkgInfo.HandleMap.end()) {
				return AssetHandle<T>(0,nullptr);
			}

			Asset asset = pkgInfo.AssetIndex[pkgIt->second];
			
			Stream input = Stream(pkgInfo.Path, Stream::Mode::Read, true);
			input.Seek(asset.Offset);
			
			for (auto& handler : mContentHandlers) {
				if (handler->GetAssetType() != asset.Type)
					continue;
				if (!MatchCast<T>(handler->GetOutputType())) {
					return AssetHandle<T>(0,nullptr);
				}
				void* loadedAsset = handler->LoadAsset(input, asset.Size);
				input.Close();

				if (nameIt != mNameToHandle[package].end()) {
					mLoadedAssets.emplace(nameIt->second,LoadedAssetInfo{
						asset.Type,
						std::type_index(typeid(T)), 
						new std::uint32_t(1), 
						loadedAsset 
					});

					return AssetHandle<T>(nameIt->second, mLoadedAssets.at(nameIt->second).ReferenceCounter);
				}

				mLoadedAssets.emplace(mHandleHead, LoadedAssetInfo{
					asset.Type,
					std::type_index(typeid(T)),
					new std::uint32_t(1),
					loadedAsset,
				});

				mNameToHandle[package].emplace(path,mHandleHead);
				mHandleHead++;
				return AssetHandle<T>(mHandleHead-1, mLoadedAssets.at(mHandleHead-1).ReferenceCounter);
			}
			return AssetHandle<T>(0,nullptr);
		}

		template<typename T>
		inline bool MatchCast(std::type_index output) {
			return std::type_index(typeid(T)) == output;
		}

		void ReleaseInternal();


		struct LoadedAssetInfo {
			AssetType Type;
			std::type_index OutputType;
			std::uint32_t* ReferenceCounter;
			void* LoadedAsset;
		};

		std::vector<PackageInfo> mPackageIndexes;	
		std::vector<std::map<std::string, std::size_t>> mNameToHandle;
		std::map<std::size_t, LoadedAssetInfo> mLoadedAssets;
		std::vector<std::unique_ptr<IContentHandler>> mContentHandlers;
		std::size_t mHandleHead = 1;


		static Content* sContentPtr;
	};
}
#include "Content.inl"
