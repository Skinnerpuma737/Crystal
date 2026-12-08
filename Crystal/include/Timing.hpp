#pragma once
#include <chrono>
#include <vector>

namespace Cry {
	class Time {
	public:
		/**
		 * @brief
		 * Gets the time between frames
		 * @returns Delatime
		 */
		static const float& DeltaTime();
		
		/**
		 * @brief
		 * Gets the time between fixed updates
		 * @returns Fixed Timestep
		 */
		static const float& FixedTimestep();
		
		/**
		 * @brief
		 * Gets a smoothing factor between 0 and 1
		 * to smooth out fixed updates
		 * @returns Factor to interpolate
		 */
		static const float& InterpolationFactor();
		
		/**
		 * @brief
		 * Sets the fixed timestep
		 * @param step The timestep to set default: (1/60)
		 */
		static void SetFixedTimestep(
			const float& step);

		/**
		 * @brief
		 * Sets the interpolation factor
		 * @details
		 * This is set internally
		 */
		static void SetInterpolationFactor(const float& factor);
		static void Update();

	private:
		friend class Updater;
		static float sFixedTimeStep;
		static float sDeltaTime;
		static float sInterpolationFactor;

		using TimePoint = std::chrono::steady_clock::time_point;
		static TimePoint sLastUpdate;
	};
} // namespace Cry
