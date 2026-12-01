#include "Application.hpp"

#include "Init.hpp"
#include "Timing.hpp"
#include "contentHandlers/ShaderHandler.hpp"
#include "contentHandlers/TextureHandler.hpp"
#include "entities/EntityHandler.hpp"

#include <memory>
#define SDL_MAIN_HANDLED
#include "Content.hpp"
#include "entities/systems/TransformSystem.hpp"
#include "generic/Logger.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_main.h>
#include "input/Input.hpp"
// #include "sol/sol.hpp"
using namespace Cry;

Application::Application() {}

void Application::Run() {
	bool quit = false;
	SDL_Event event;

	Content::RegisterContentHandler(
		std::move(std::make_unique<TextureHandler>()));
	Content::RegisterContentHandler(
		std::move(std::make_unique<ShaderHandler>()));

	EntityHandler::AddSystem(std::move(std::make_unique<TransformSystem>()));
	constexpr float delta = 1.0f/60.0f;
	Time::SetFixedTimestep(delta);
	Time::Update();
	

	float accumulatedTime = 0;
	Start();
	
	while (!quit) {
		Time::Update();
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				quit = true;
			}
		}

		Input::Update();
		accumulatedTime += Time::DeltaTime();
		while (accumulatedTime > Time::FixedTimestep()) {
			accumulatedTime -= Time::FixedTimestep();
			FixedUpdate();
			EntityHandler::FixedUpdate();
		}
		Time::SetInterpolationFactor(accumulatedTime / Time::FixedTimestep());


		Update();
		EntityHandler::Update();
		Render();
		Logger::Update();
	}
	Exit();
	Logger::Update();
}
