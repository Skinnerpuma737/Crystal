#pragma once
#include "generic/RefCounter.hpp"

#include <functional>

namespace Cry {
	template<typename T>
	class Resource {
	public:
		Resource(
			T*                                      type     = nullptr,
			std::function<void(RefCounted<T> type)> releaser = nullptr) {
			mRefCountedType = type;
			mReleaser       = releaser;
		}

		virtual ~Resource() {
			if (!mRefCountedType || mRefCountedType.GetReferenceCount() > 1) {
				return;
			}

			if (mReleaser) {
				mReleaser(mRefCountedType);
			}
		}

		T* Get() {
			return mRefCountedType.Get();
		}

		T& operator *() {
			return *mRefCountedType;
		}

		T* operator ->() {
			return mRefCountedType;
		}

		operator T*() {
			return mRefCountedType;
		}

	private:
		RefCounted<T>                           mRefCountedType = nullptr;
		std::function<void(RefCounted<T> type)> mReleaser       = nullptr;
	};
} // namespace Cry
