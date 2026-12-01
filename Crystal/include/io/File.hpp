#pragma once

#include <cstdint>
#include <filesystem>
#include <vector>

namespace Cry {
	struct FileInfo {
		std::filesystem::path Path;
		std::uint64_t         Size;
	};

	class File {
	public:
		static void GlobDirectoryRecursive(
			const std::filesystem::path& path,
			std::vector<FileInfo>&       filesOut);
	};
} // namespace Cry
