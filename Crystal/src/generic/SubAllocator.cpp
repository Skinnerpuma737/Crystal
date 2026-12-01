#include "generic/SubAllocator.hpp"

#include <cassert>
#include <cstddef>

using namespace Cry;

SubAllocator::SubAllocator(
	const std::size_t& block) {
	mBlock = block;
}

std::size_t SubAllocator::GetOffset(
	const std::size_t& size) {
	std::size_t offset = 0;

	for (auto& [start, end] : mAllocatedRegions) {
		if (offset < start && offset + size < start) {
			assert(offset < mBlock);
			assert(offset + size < mBlock);
			mAllocatedRegions.emplace(offset, offset + size);
			return offset;
		}
		offset = end + 1;
	}
	assert(offset < mBlock);
	assert(offset + size <= mBlock);
	mAllocatedRegions.emplace(offset, offset + size);
	return offset;
}

void SubAllocator::FreeRegion(
	const std::size_t& start) {
	auto it = mAllocatedRegions.find(start);
	if (it == mAllocatedRegions.end()) {
		return;
	}
	mAllocatedRegions.erase(it);
}
