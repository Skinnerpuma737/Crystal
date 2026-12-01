#pragma once
#include "SDL3/SDL_iostream.h"
#include "generic/RefCounter.hpp"

#include <cstddef>
#include <filesystem>

namespace Cry {
	class Stream {
	public:
		enum class Mode {
			Read,
			Write,
			WriteNonexisting,
			Append,
			Update,
			Replace,
			ReadWrite_Nonexisting,
			ReadAppend,
		};

		enum class Whence {
			Start   = SDL_IO_SEEK_SET,
			Current = SDL_IO_SEEK_CUR,
			End     = SDL_IO_SEEK_END,
		};

		enum class Status {
			Ready     = SDL_IO_STATUS_READY,
			Error     = SDL_IO_STATUS_ERROR,
			End       = SDL_IO_STATUS_EOF,
			NotReady  = SDL_IO_STATUS_NOT_READY,
			ReadOnly  = SDL_IO_STATUS_READONLY,
			WriteOnly = SDL_IO_STATUS_WRITEONLY,
		};

		Stream(
			const std::filesystem::path& file,
			const Mode&                  mode,
			const bool&                  binary = false);
		Stream(
			void*              mem,
			const std::size_t& size);

		virtual ~Stream();

		RefCounted<SDL_IOStream> GetStreamPtr();

		bool                     Close();
		bool                     Flush();

		std::int64_t             Seek(
			const std::int64_t& offset,
			const Whence&       whence = Whence::Start);
		std::int64_t GetOffset();
		std::int64_t GetSize();
		Status       GetStatus();

		std::size_t  Read(
			void*              dest,
			const std::size_t& size);

		template<typename T>
		inline std::size_t Read(
			T* dest) {
			std::size_t size = Read(static_cast<void*>(dest),
									sizeof(T));
			if (size != sizeof(T)) {
				*dest = T{};
				return 0;
			}
			return size;
		}

		std::size_t Write(
			const void*        data,
			const std::size_t& size);

		template<typename T>
		inline std::size_t Write(
			const T* data) {
			return Write(static_cast<const void*>(data),
						 sizeof(T));
		}

		std::size_t Peek(
			void*              dest,
			const std::size_t& size);

		template<typename T>
		inline std::size_t Peek(
			const T* dest) {
			std::size_t size = Peek(static_cast<void*>(dest),
									sizeof(T));
			if (size != sizeof(T)) {
				*dest = T{};
				return 0;
			}
			return size;
		}

	private:
		Mode                     mStreamMode  = Mode::Read;
		bool                     mBinary      = false;

		RefCounted<SDL_IOStream> mIOStreamPtr = nullptr;
	};
} // namespace Cry
