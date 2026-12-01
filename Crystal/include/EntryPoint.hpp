#pragma once
#include "Application.hpp"
#include "Init.hpp"

#include <memory>

namespace Cry {
	extern Application* CreateApplication();
}

int main(
	int   argc,
	char* argv[]) {
	Cry::Init::PreApplication();
	Cry::Application* app(Cry::CreateApplication());
	app->Run();
	delete app;

	Cry::Init::Release();
	return 0;
}
