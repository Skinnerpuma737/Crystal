#pragma once
// #define DEBUG_SCOPE
#ifdef DEBUG_SCOPE
#include <iostream>
#include <stacktrace>
#endif
namespace Cry {

	class RefCounter {
	public:
		RefCounter();
		RefCounter(
			RefCounter& other);
		RefCounter(
			const RefCounter& other);
		virtual ~RefCounter();

		const unsigned int& GetReferenceCount() const;

		void                operator =(
			RefCounter rhs);

	private:
		unsigned int* mReferenceCounter = nullptr;
	};

	template<typename T>
	class RefCounted {
	public:
		RefCounted(
			T* ptr = nullptr) {
			mPtr = ptr;
		}

		RefCounted(
			RefCounted<T>& other) {
			mPtr              = other.mPtr;
			mReferenceCounter = other.mReferenceCounter;
		}

		RefCounted(
			const RefCounted<T>& other) {
			mPtr              = other.mPtr;
			mReferenceCounter = other.mReferenceCounter;
		}

		~RefCounted() {
#ifdef DEBUG_SCOPE
			std::cout << __PRETTY_FUNCTION__
					  << " Reference count at: " << *mReferenceCounter << " at "
					  << std::stacktrace::current()[1].source_file() << ":"
					  << std::stacktrace::current()[1].source_line() << "\n";
#endif
		}

		const unsigned int& GetReferenceCount() const {
			return mReferenceCounter.GetReferenceCount();
		}

		T* Get() {
			return mPtr;
		}

		T& operator *() {
			return *mPtr;
		}

		T* operator ->() {
			return mPtr;
		}

		operator T*() {
			return mPtr;
		}

		void operator =(
			RefCounted<T> rhs) {
			if (mPtr == rhs.mPtr) {
				return;
			}

			mPtr              = rhs.mPtr;
			mReferenceCounter = rhs.mReferenceCounter;
		}

	private:
		T*         mPtr = nullptr;
		RefCounter mReferenceCounter;
	};
} // namespace Cry
