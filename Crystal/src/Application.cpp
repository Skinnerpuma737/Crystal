#include "Application.hpp"
#include "Init.hpp"
#include "Timing.hpp"
#include "contentHandlers/ShaderHandler.hpp"
#include "contentHandlers/TextureHandler.hpp"
#include "entities/EntityHandler.hpp"
#include <memory>
#define SDL_MAIN_HANDLED
#include <SDL3/SDL_main.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>

#include "rendering/GraphicsContext.hpp"
#include "generic/Logger.hpp"
#include "Content.hpp"
#include "entities/systems/TransformSystem.hpp"
//#include "sol/sol.hpp"
using namespace Cry;

Application::Application() {
}

void Application::Run() {
	bool quit = false;
	SDL_Event event;
	
	Content::RegisterContentHandler(std::move(std::make_unique<TextureHandler>()));
	Content::RegisterContentHandler(std::move(std::make_unique<ShaderHandler>()));

	std::unique_ptr<TransformSystem> transformSystem = std::make_unique<TransformSystem>();	
	Time::Update();
	Start();
	while (!quit) 
	{
		Time::Update();
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				quit = true;
			}
		}

		Update();
		EntityHandler::Update();
		Render();
		Logger::Update();
	}
	Exit();
	Logger::Update();
}
