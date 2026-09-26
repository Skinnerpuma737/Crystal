#pragma once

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
			if (*mReferenceCounter <= 0) {
				delete mReferenceCounter;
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
				if (*mReferenceCounter == 0) {
					delete mReferenceCounter;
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