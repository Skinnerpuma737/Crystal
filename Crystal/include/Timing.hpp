#pragma once
#include <chrono>
#include <vector>

namespace Cry {
	class Time {
	public:
		static const float& DeltaTime();
		static const float& FixedTimestep();
		static const float& InterpolationFactor();

		static void SetFixedTimestep(
			const float& step);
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

	class IUpdate;
	class IFixed;

	class Updater {
	public:
		Updater();
		virtual ~Updater();

		static void Add(
			IUpdate* updatable);
		static void Add(
			IFixed* updatable);

		static void Remove(
			IUpdate* updatable);
		static void Remove(
			IFixed* updatable);

		void Update();

	private:
		std::vector<IUpdate*> mUpdate;
		std::vector<IFixed*> mFixed;
		float mAccumulatedTime = 0;

		static Updater* sUpdater;
	};
} // namespace Cry
