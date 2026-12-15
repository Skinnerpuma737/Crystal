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
		/**
		 * @brief
		 * Recursively searches a directory tree for all files
		 * and appends them into a vector
		 * @param path The file path to search
		 * @param filesOut The vector to append into
		 */
		static void GlobDirectoryRecursive(
			const std::filesystem::path& path,
			std::vector<FileInfo>&       filesOut);
	};
} // namespace Cry
