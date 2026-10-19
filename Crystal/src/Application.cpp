#include "Application.hpp"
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
using namespace Cry;

Application::Application() {

}

void Application::Run() {
	bool quit = false;
	SDL_Event event;
	
	EntityHandler* ecsHandler = new EntityHandler();
	Content* contentHandler = new Content();
	GraphicsContext* ctx = new GraphicsContext();
	ctx->Init();

	Content::RegisterContentHandler(std::move(std::make_unique<TextureHandler>()));
	Content::RegisterContentHandler(std::move(std::make_unique<ShaderHandler>()));
	//Logger::Log("info");
	//Logger::LogWarning("warning");
	//Logger::LogError("error");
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
		Render();
		Logger::Update();
	}
	Exit();
	Logger::Update();
	Content::Release();	
	ctx->Release();
	delete ecsHandler;
	delete contentHandler;
	delete ctx;
	Logger::Update();
}
