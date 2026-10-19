#include "Timing.hpp"
#include <chrono>

using namespace Cry;

float Time::sDeltaTime = 0;
float Time::sFixedTimeStep = (1.0f/60.0f);
Time::TimePoint Time::sLastUpdate;
const float& Time::DeltaTime() {
	return sDeltaTime;
}

const float& Time::FixedTimestep() {
	return sFixedTimeStep;
}

void Time::SetFixedTimestep(const float& step) {
	sFixedTimeStep = step;
}

void Time::Update() {
	using namespace std::chrono;
	TimePoint now = steady_clock::now();
	sDeltaTime = duration_cast<microseconds>(now - sLastUpdate).count() / 1000000.0f;
	sLastUpdate = now;
}
