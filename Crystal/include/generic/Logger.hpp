#pragma once
#include <iostream>
#include <memory>
#include <mutex>
#include <queue>

namespace Cry {
	class Logger {
	public:
		Logger();

		static void Log(
			const std::string& msg);
		static void LogWarning(
			const std::string& msg);
		static void LogError(
			const std::string& msg);

		static void Update();

	private:
		std::queue<std::string>        mPending;
		std::mutex                     mPendingMutex;

		static std::shared_ptr<Logger> sLoggerPtr;
	};
} // namespace Cry
