#include "generic/RefCounter.hpp"

using namespace Cry;

RefCounter::RefCounter() {
	mReferenceCounter = new unsigned int(1);
}

RefCounter::RefCounter(
	RefCounter& other) {
	mReferenceCounter = other.mReferenceCounter;
	if (mReferenceCounter) {
		(*mReferenceCounter)++;
	}
}

RefCounter::RefCounter(
	const RefCounter& other) {
	mReferenceCounter = other.mReferenceCounter;
	if (mReferenceCounter) {
		(*mReferenceCounter)++;
	}
}

RefCounter::~RefCounter() {
	if (!mReferenceCounter) {
		return;
	}
	(*mReferenceCounter)--;
	if (*mReferenceCounter <= 0) {
		delete mReferenceCounter;
		mReferenceCounter = nullptr;
	}
}

const unsigned int& RefCounter::GetReferenceCount() const {
	return *mReferenceCounter;
}

void RefCounter::operator =(
	RefCounter rhs) {
	if (mReferenceCounter) {
		(*mReferenceCounter)--;
		if (*mReferenceCounter <= 0) {
			delete mReferenceCounter;
		}
	}
	mReferenceCounter = rhs.mReferenceCounter;
	(*mReferenceCounter)++;
}
