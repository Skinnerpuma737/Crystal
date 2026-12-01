#include "Content.hpp"

#include "io/File.hpp"
#include "io/Stream.hpp"

#include <algorithm>
#include <regex>
#include <stdexcept>

using namespace Cry;

IContentHandler::IContentHandler(
	const AssetType& type,
	const std::type_index& outputType) : mOutputType(outputType) {
	mAssetType = type;
}

const AssetType& IContentHandler::GetAssetType() {
	return mAssetType;
}

const std::type_index& IContentHandler::GetOutputType() {
	return mOutputType;
}

Content* Content::sContentPtr = nullptr;

Content::Content() {
	if (!sContentPtr) {
		sContentPtr = this;
		return;
	}
	delete this;
}

Content::~Content() {
	if (sContentPtr == this) {
		sContentPtr = nullptr;
	}
}

void Content::CreatePackage(
	const std::string& path,
	const std::string& out) {

	std::vector<FileInfo> knownFiles;
	std::vector<std::pair<std::string, Asset>> writtenFiles;
	File::GlobDirectoryRecursive(path, knownFiles);

	Stream output = Stream(out, Stream::Mode::Write, true);
	std::int64_t offset = 0;
	std::int64_t preOffset = 0;
	std::int64_t size = 0;
	AssetType type = 0;
	for (auto& [fpath, _] : knownFiles) {
		offset = 0;
		preOffset = 0;
		std::string ext = fpath.extension().string();

		for (auto& handler : sContentPtr->mContentHandlers) {
			if (!handler->HandlerMatchesFiletype(ext)) {
				continue;
			}
			Stream input = Stream(fpath.string(), Stream::Mode::Read, true);
			preOffset = output.GetOffset();
			handler->PackageFile(input, output, ext);
			input.Close();
			offset = output.GetOffset();
			size = offset - preOffset;
			type = handler->GetAssetType();
			break;
		}

		if (!offset) {
			// failed to find handler
			continue;
		}

		Asset asset{
			.Type = type,
			.Offset = preOffset,
			.Size = size,
		};

		writtenFiles.push_back({ fpath.string(), asset });
	}
	offset = output.GetOffset();

	for (auto& [file, asset] : writtenFiles) {
		if (path.back() != '/' && path.back() != '\\') {
			file.erase(0, path.length());
		} else {
			file.erase(0, path.length() - 1);
		}
		std::replace(file.begin(), file.end(), '\\', '/');
		// file = std::regex_replace(file,std::regex("\\.\\/"), "");
		std::size_t length = file.length();

		output.Write<std::size_t>(&length);
		output.Write(file.c_str(), length);
		output.Write<Asset>(&asset);
	}

	std::size_t count = writtenFiles.size();
	output.Write<std::size_t>(&count);
	output.Write<std::int64_t>(&offset);
}

void Content::LoadPackageIndex(
	const std::string& path) {
	Stream input = Stream(path, Stream::Mode::Read, true);

	std::size_t indexCount;
	std::int64_t indexOffset;

	input.Seek(-sizeof(std::size_t) - sizeof(std::int64_t), Stream::Whence::End);
	input.Read<std::size_t>(&indexCount);
	input.Read<std::int64_t>(&indexOffset);

	input.Seek(indexOffset);

	PackageInfo pendingPackage{
		.Path = path,
	};

	std::size_t length = 0;
	Asset asset{};
	for (std::size_t i = 0; i < indexCount; i++) {
		input.Read<std::size_t>(&length);

		char* entry = new char[length + 1];
		input.Read(entry, length);
		entry[length] = '\0';

		input.Read<Asset>(&asset);

		pendingPackage.HandleMap.emplace(std::string(entry, length), i);
		pendingPackage.AssetIndex.push_back(asset);
		delete[] entry;
	}

	std::string mnt = path;
	std::size_t ext = mnt.find_last_of('.');

	if (ext != std::string::npos) {
		mnt.erase(ext, mnt.length());
	}

	if (mnt.back() != ':') {
		mnt.push_back(':');
	}

	if (sContentPtr->mPackageIndexes.find(mnt) != sContentPtr->mPackageIndexes.end()) {
		throw std::runtime_error("Cannot mount to already mounted point");
	}

	sContentPtr->mPackageIndexes.emplace(mnt, pendingPackage);
}

void Content::RegisterContentHandler(
	std::unique_ptr<IContentHandler> handler) {
	sContentPtr->mContentHandlers.push_back(std::move(handler));
}

void Content::Release() {
	sContentPtr->ReleaseInternal();
}

void Content::ReleaseInternal() {
	for (auto& asset : mLoadedAssets) {
		for (auto& handler : mContentHandlers) {
			if (handler->GetAssetType() != asset.second.Type) {
				continue;
			}
			if (handler->GetOutputType() != asset.second.OutputType) {
				continue;
			}

			handler->ReleaseAsset(asset.second.LoadedAsset);
			delete asset.second.ReferenceCounter;
			asset.second.ReferenceCounter = nullptr;
			break;
		}
	}
	mLoadedAssets.clear();
}
