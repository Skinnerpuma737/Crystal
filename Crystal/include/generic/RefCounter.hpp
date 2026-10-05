#pragma once
//#define DEBUG_SCOPE
#ifdef DEBUG_SCOPE
#include <iostream>
#include <stacktrace>
#endif
namespace Cry {
	template<typename T>
	class RefCounter {
	public:
		RefCounter(T* ptr = nullptr) {
			mPtr = ptr;
			if (mPtr) {
				mReferenceCounter = new unsigned int(0);
				(*mReferenceCounter)++;
			}
		}

		RefCounter(RefCounter<T>& other) {	
			mPtr = other.mPtr;
			mReferenceCounter = other.mReferenceCounter;
			if (mPtr) {
				(*mReferenceCounter)++;
			}
		}

		RefCounter(const RefCounter<T>& other) {	
			mPtr = other.mPtr;
			mReferenceCounter = other.mReferenceCounter;
			if (mPtr) {
				(*mReferenceCounter)++;
			}
		}

		~RefCounter() {
			if (!mReferenceCounter)
				return;
			(*mReferenceCounter)--;
#ifdef DEBUG_SCOPE
			std::cout << __PRETTY_FUNCTION__ << " Reference count at: " << *mReferenceCounter << " at " << std::stacktrace::current()[1].source_file() << ":" << std::stacktrace::current()[1].source_line() << "\n";
#endif
			if (*mReferenceCounter <= 0) {
				delete mReferenceCounter;
				mReferenceCounter = nullptr;
			}
		}

		unsigned int GetReferenceCount() {
			return *mReferenceCounter;
		}

		T* Get() {
			return mPtr;
		}

		T& operator*() {
			return *mPtr;
		}

		T* operator->() {
			return mPtr;
		}

		operator T* () {
			return mPtr;
		}

		void operator=(RefCounter<T> rhs) {
			if (mPtr == rhs.mPtr)
				return;

			if (mPtr && mReferenceCounter) {
				(*mReferenceCounter)--;
#ifdef DEBUG_SCOPE
				std::cout << __PRETTY_FUNCTION__ << " Reference count at: " << *mReferenceCounter << " at " << std::stacktrace::current()[1].source_file() << ":" << std::stacktrace::current()[1].source_line() << "\n";
#endif
				if (*mReferenceCounter == 0) {
					delete mReferenceCounter;
					mReferenceCounter = nullptr;
				}
			}

			mPtr = rhs.mPtr;
			if (mPtr) {
				mReferenceCounter = rhs.mReferenceCounter;
				(*mReferenceCounter)++;
			}

		}


	private:
		T* mPtr = nullptr;
		unsigned int* mReferenceCounter = nullptr;
	};
}
