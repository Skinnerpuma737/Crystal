#include "Application.hpp"
#define SDL_MAIN_HANDLED
#include <SDL3/SDL_main.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>

#include "rendering/GraphicsContext.hpp"


using namespace Cry;

Application::Application() {

}

void Application::Run() {
	bool quit = false;
	SDL_Event event;

	GraphicsContext* ctx = new GraphicsContext();
	ctx->Init();

	Start();
	while (!quit) {
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				quit = true;
			}
		}

		Update();
		Render();
	}
	Exit();
	ctx->Release();
	delete ctx;
}