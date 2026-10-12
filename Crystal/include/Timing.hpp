#pragma once
#include <chrono>
namespace Cry {
	class Time {
	public:
		static const float& DeltaTime();
		static const float& FixedTimestep();

		static void Update();
	private:
		static float sFixedTimeStep;
		static float sAccumulatedTime;

		static float sDeltaTime;
		
	};
}
