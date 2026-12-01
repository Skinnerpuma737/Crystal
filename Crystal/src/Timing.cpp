#include "Timing.hpp"

#include "IFixed.hpp"
#include "IUpdate.hpp"

#include <chrono>
using namespace Cry;

float Time::sDeltaTime = 0;
float Time::sFixedTimeStep = (1.0F / 60.0F);
float Time::sInterpolationFactor = 0;
Time::TimePoint Time::sLastUpdate;

const float& Time::DeltaTime() {
	return sDeltaTime;
}

const float& Time::FixedTimestep() {
	return sFixedTimeStep;
}

const float& Time::InterpolationFactor() {
	return sInterpolationFactor;
}

void Time::SetFixedTimestep(
	const float& step) {
	sFixedTimeStep = step;
}

void Time::SetInterpolationFactor(
	const float& factor) {
	sInterpolationFactor = factor;
}

void Time::Update() {
	using namespace std::chrono;
	TimePoint now = steady_clock::now();
	sDeltaTime = duration_cast<microseconds>(now - sLastUpdate).count() / 1000000.0F;
	sLastUpdate = now;
}

Updater* Updater::sUpdater = nullptr;

Updater::Updater() {
	if (!sUpdater) {
		sUpdater = this;
		return;
	}
	delete this;
}

Updater::~Updater() {
	if (sUpdater == this) {
		sUpdater = nullptr;
	}
}

void Updater::Add(
	IUpdate* updatable) {
	sUpdater->mUpdate.push_back(updatable);
}

void Updater::Add(
	IFixed* updatable) {
	sUpdater->mFixed.push_back(updatable);
}

void Updater::Remove(
	IUpdate* updatable) {}

void Updater::Remove(
	IFixed* updatable) {}

void Updater::Update() {}
