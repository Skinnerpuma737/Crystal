#include "generic/Logger.hpp"

#include <stacktrace>
using namespace Cry;

std::shared_ptr<Logger> Logger::sLoggerPtr = nullptr;

Logger::Logger() {
	if (!sLoggerPtr) {
		sLoggerPtr = std::shared_ptr<Logger>(this);
		return;
	}
	delete this;
}

void Logger::Log(
	const std::string& msg) {
	if (!sLoggerPtr) {
		new Logger();
	}

	std::unique_lock lock(sLoggerPtr->mPendingMutex);
	sLoggerPtr->mPending.push("[INFO]: " + msg);
}

void Logger::LogWarning(
	const std::string& msg) {
	if (!sLoggerPtr) {
		new Logger();
	}

	std::unique_lock lock(sLoggerPtr->mPendingMutex);
	sLoggerPtr->mPending.push("\033[33m[WARNING]: " + msg);
}

void Logger::LogError(
	const std::string& msg) {
	if (!sLoggerPtr) {
		new Logger();
	}

	std::unique_lock lock(sLoggerPtr->mPendingMutex);
	sLoggerPtr->mPending.push("\033[0;31m[ERROR]: " +
							  msg +
							  " at " +
							  std::stacktrace::current()[1].source_file() +
							  ":" +
							  std::to_string(std::stacktrace::current()[1].source_line()) +
							  "");
	lock.unlock();
	Update();
}

void Logger::Update() {
	if (!sLoggerPtr) {
		new Logger();
	}

	std::unique_lock lock(sLoggerPtr->mPendingMutex);
	while (!sLoggerPtr->mPending.empty()) {
		std::cout << sLoggerPtr->mPending.front() << "\033[0m\n";
		sLoggerPtr->mPending.pop();
	}
}
