#include "io/Stream.hpp"

#include "SDL3/SDL_iostream.h"

#include <cassert>

using namespace Cry;

Stream::Stream(
	const std::filesystem::path& path,
	const Mode& mode,
	const bool& binary) {

	assert(static_cast<int>(mode) >= 0 && static_cast<int>(mode) <= static_cast<int>(Mode::ReadAppend));
	const char* modes[] = { "r", "w", "wx", "a", "r+", "w+", "w+x", "a+" };
	std::string modeStr = modes[static_cast<int>(mode)];
	if (binary) {
		modeStr += "b";
	}

	std::string pathString = path.string();
	mIOStreamPtr = SDL_IOFromFile(pathString.c_str(), modeStr.c_str());
	mStreamMode = mode;
}

Stream::Stream(
	void* mem,
	const std::size_t& size) {
	mIOStreamPtr = SDL_IOFromMem(mem, size);
	mStreamMode = Mode::ReadWrite_Nonexisting;
}

Stream::~Stream() {
	if (!mIOStreamPtr || mIOStreamPtr.GetReferenceCount() > 1) {
		return;
	}
	Close();
}

RefCounted<SDL_IOStream> Stream::GetStreamPtr() {
	return mIOStreamPtr;
}

bool Stream::Close() {
	bool b = SDL_CloseIO(mIOStreamPtr);
	mIOStreamPtr = nullptr;
	return b;
}

bool Stream::Flush() {
	return SDL_FlushIO(mIOStreamPtr);
}

std::int64_t Stream::Seek(
	const std::int64_t& offset,
	const Whence& mode) {
	return SDL_SeekIO(mIOStreamPtr, offset, static_cast<SDL_IOWhence>(mode));
}

std::int64_t Stream::GetOffset() {
	return SDL_TellIO(mIOStreamPtr);
}

std::int64_t Stream::GetSize() {
	return SDL_GetIOSize(mIOStreamPtr);
}

Stream::Status Stream::GetStatus() {
	return static_cast<Status>(SDL_GetIOStatus(mIOStreamPtr));
}

std::size_t Stream::Read(
	void* dest,
	const std::size_t& size) {
	return SDL_ReadIO(mIOStreamPtr, dest, size);
}

std::size_t Stream::Write(
	const void* data,
	const std::size_t& size) {
	return SDL_WriteIO(mIOStreamPtr, data, size);
}

std::size_t Stream::Peek(
	void* dest,
	const std::size_t& size) {
	std::size_t read = Read(dest, size);
	Seek(-static_cast<std::int64_t>(read), Whence::Current);
	return read;
}
