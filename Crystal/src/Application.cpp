#include "Application.hpp"
#define SDL_MAIN_HANDLED

using namespace Cry;

Application::Application() {

}

void Application::Run() {
	bool quit = false;

	Start();
	while (!quit) {
		Update();
		Render();
	}
	Exit();
}