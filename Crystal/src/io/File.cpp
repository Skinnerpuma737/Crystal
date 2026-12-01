#include "io/File.hpp"

#include <SDL3/SDL_filesystem.h>
using namespace Cry;

void File::GlobDirectoryRecursive(
	const std::filesystem::path& path,
	std::vector<FileInfo>& filesOut) {
	struct EnumerationContext {
		std::vector<FileInfo>& FilesOut;
		SDL_PathInfo Info;
		std::filesystem::path Path;
		std::vector<std::filesystem::path> DirectoriesToSearch;
	};

	EnumerationContext ctx{ filesOut };

	auto enumeration = [](void* user, const char* dir, const char* file) -> SDL_EnumerationResult {
		auto& [filesOut, info, pendingPath, directoriesToSearch] = *static_cast<EnumerationContext*>(user);
		pendingPath = dir;
		pendingPath += file;
		SDL_GetPathInfo(pendingPath.string().c_str(), &info);

		if (info.type == SDL_PathType::SDL_PATHTYPE_DIRECTORY) {
			pendingPath += "/";
			directoriesToSearch.push_back(pendingPath);
			return SDL_EnumerationResult::SDL_ENUM_CONTINUE;
		}
		filesOut.push_back({ pendingPath, info.size });
		return SDL_EnumerationResult::SDL_ENUM_CONTINUE;
	};

	SDL_EnumerateDirectory(path.string().c_str(), enumeration, static_cast<void*>(&ctx));
	for (int i = 0; i < ctx.DirectoriesToSearch.size(); i++) {
		SDL_EnumerateDirectory(ctx.DirectoriesToSearch[i].string().c_str(), enumeration, static_cast<void*>(&ctx));
	}
}
