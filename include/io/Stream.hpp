#pragma once
#include "SDL3/SDL_iostream.h"
#include "generic/RefCounter.hpp"

#include <cstddef>
#include <filesystem>

namespace Cry {
	class Stream {
	public:
		/**
		 * @brief
		 * The mode the stream is accessing files in
		 * Read -> Read file must exist,
		 * Write -> Create empty file for writing
		 * WriteNonexisting -> Create empty file for writing, if exists fail,
		 * Append -> Append data to end of file, if no file exists create it,
		 * Update -> Open a file for updating read/write, must exist,
		 * Replace -> Open a file for read/write, replace if exists,
		 * ReadWrite_Nonexisting -> Open a file for read/write, if exists fail,
		 * ReadAppend -> Open a file for reading and appending, create if doesnt exist
		 */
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

		/**
		 * @brief
		 * Which end of the stream to seek from
		 */
		enum class Whence {
			Start = SDL_IO_SEEK_SET,
			Current = SDL_IO_SEEK_CUR,
			End = SDL_IO_SEEK_END,
		};

		/**
		 * @brief
		 * Status of the stream
		 */
		enum class Status {
			Ready = SDL_IO_STATUS_READY,
			Error = SDL_IO_STATUS_ERROR,
			End = SDL_IO_STATUS_EOF,
			NotReady = SDL_IO_STATUS_NOT_READY,
			ReadOnly = SDL_IO_STATUS_READONLY,
			WriteOnly = SDL_IO_STATUS_WRITEONLY,
		};
		Stream() = default;
		/**
		 * @brief
		 * Opens a stream for a file
		 * @param file File path to use
		 * @param mode Mode to open the path in
		 * @param binary Is the stream in binary mode
		 */
		Stream(
			const std::filesystem::path& file,
			const Mode& mode,
			const bool& binary = false);

		/**
		 * @brief
		 * Opens a stream from a memory block
		 * @param mem Pointer to memory block
		 * @param size Size of memory block
		 */
		Stream(
			void* mem,
			const std::size_t& size);

		virtual ~Stream();

		RefCounted<SDL_IOStream> GetStreamPtr();

		/**
		 * @brief
		 * Closes the stream
		 * @returns If the stream closed
		 */
		bool Close();

		/**
		 * @brief
		 * Flushes the stream
		 * @returns If the stream flushed
		 */
		bool Flush();

		/**
		 * @brief
		 * Seeks to a position in the stream
		 * @param offset Offset in bytes in the stream
		 * @param whence Which end of the stream to start from
		 */
		std::int64_t Seek(
			const std::int64_t& offset,
			const Whence& whence = Whence::Start);

		/**
		 * @brief
		 * Gets the offset of the stream
		 * @returns Offset of the stream
		 */
		std::int64_t GetOffset();

		/**
		 * @brief
		 * Gets the size of the stream
		 * @returns The size of the stream
		 */
		std::int64_t GetSize();

		/**
		 * @brief
		 * Gets the status of the stream
		 * @returns Stream status
		 */
		Status GetStatus();

		/**
		 * @brief
		 * Reads data from the stream
		 * @param dest Destination to read into
		 * @param size Size of data to read
		 * @returns Actual size read
		 */
		std::size_t Read(
			void* dest,
			const std::size_t& size);

		/**
		 * @brief
		 * Reads data from the stream
		 * @param dest Destination to read into
		 * @returns Actual size read
		 */
		template<typename T>
		inline std::size_t Read(
			T* dest) {
			std::size_t size = Read(static_cast<void*>(dest), sizeof(T));
			if (size != sizeof(T)) {
				*dest = T{};
				return 0;
			}
			return size;
		}

		/**
		 * @brief
		 * Writes data into the stream
		 * @param data Data to write into the stream
		 * @param size Size of data to write
		 * @returns The actual size written
		 */
		std::size_t Write(
			const void* data,
			const std::size_t& size);

		/**
		 * @brief
		 * Writes data into the stream
		 * @param data Data to write into the stream
		 * @returns The actual size written
		 */
		template<typename T>
		inline std::size_t Write(
			const T* data) {
			return Write(static_cast<const void*>(data), sizeof(T));
		}

		/**
		 * @brief
		 * Reads data from the stream without advancing the position
		 * @param dest Destination to read into
		 * @param size Size of data to read
		 * @returns Actual size read
		 */
		std::size_t Peek(
			void* dest,
			const std::size_t& size);

		/**
		 * @brief
		 * Reads data from the stream without advancing the position
		 * @param dest Destination to read into
		 * @returns Actual size read
		 */
		template<typename T>
		inline std::size_t Peek(
			const T* dest) {
			std::size_t size = Peek(static_cast<void*>(dest), sizeof(T));
			if (size != sizeof(T)) {
				*dest = T{};
				return 0;
			}
			return size;
		}

	private:
		Mode mStreamMode = Mode::Read;
		bool mBinary = false;

		RefCounted<SDL_IOStream> mIOStreamPtr = nullptr;
	};
} // namespace Cry
