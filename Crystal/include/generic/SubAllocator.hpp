#pragma once

#include <cstddef>
#include <map>

namespace Cry {
	class SubAllocator {
	public:
		SubAllocator(
			const std::size_t& block);

		std::size_t GetOffset(
			const std::size_t& size);
		void FreeRegion(
			const std::size_t& start);

	private:
		std::map<std::size_t, std::size_t> mAllocatedRegions;
		std::size_t                        mBlock = 0;
	};
} // namespace Cry
