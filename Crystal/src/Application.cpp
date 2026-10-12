#include "Application.hpp"
#include "entities/EntityHandler.hpp"
#define SDL_MAIN_HANDLED
#include <SDL3/SDL_main.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>

#include "rendering/GraphicsContext.hpp"
#include "generic/Logger.hpp"

using namespace Cry;

Application::Application() {

}

void Application::Run() {
	bool quit = false;
	SDL_Event event;
	
	EntityHandler* ecsHandler = new EntityHandler();
	GraphicsContext* ctx = new GraphicsContext();
	ctx->Init();

	//Logger::Log("info");
	//Logger::LogWarning("warning");
	//Logger::LogError("error");

	Start();
	while (!quit) {
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				quit = true;
			}
		}

		Update();
		Render();
		Logger::Update();
	}
	Exit();
	Logger::Update();
	ctx->Release();
	delete ecsHandler;
	delete ctx;
	Logger::Update();
}
