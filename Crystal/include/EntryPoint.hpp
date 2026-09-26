#pragma once
#include <memory>

#include "Application.hpp"

namespace Cry {
	extern Application* CreateApplication();
}

int main(int argc, char* argv[]) {
	std::unique_ptr<Cry::Application> app(Cry::CreateApplication());

	app->Run();
	return 0;
}