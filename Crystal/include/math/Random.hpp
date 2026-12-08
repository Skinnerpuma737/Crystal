#pragma once

#include <chrono>
#include <random>

namespace Cry {
	class Random {
	public:
		/**
		 * @brief
		 * Gets a random float between the min and max
		 * @param min The minimum value
		 * @param max The maximum value
		 * @returns The random value
		 */
		static float GetFloat(
			const float& min = 0.0F,
			const float& max = 1.0F);
		
		/**
		 * @brief
		 * Gets a random int between the min and max
		 * @param min The minimum value
		 * @param max The maximum value
		 * @returns The random value
		 */
		static int GetInt(
			const int& min = 0,
			const int& max = 100);

	private:
		inline static std::mt19937 sGenerator{ static_cast<std::mt19937::result_type>(
			std::random_device()() ^
			std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch())
				.count() ^
			std::chrono::duration_cast<std::chrono::microseconds>(
				std::chrono::high_resolution_clock::now().time_since_epoch())
				.count()) };
	};

} // namespace Cry
