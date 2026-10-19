#pragma once
#include <chrono>
namespace Cry {
	class Time {
	public:
		static const float& DeltaTime();
		static const float& FixedTimestep();

		static void SetFixedTimestep(const float& step);
		static void Update();
	private:
		static float sFixedTimeStep;
		static float sDeltaTime;
		
		using TimePoint = std::chrono::steady_clock::time_point;
		static TimePoint sLastUpdate;	
	};
}
