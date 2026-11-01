#include "Init.hpp"
#include "Content.hpp"
#include "Timing.hpp"
#include "entities/EntityHandler.hpp"
#include "rendering/GraphicsContext.hpp"

using namespace Cry;

EntityHandler* Init::sEntityHandler = nullptr;
Content* Init::sContentHandler = nullptr;
GraphicsContext* Init::sGraphicsContext = nullptr;
Updater* Init::sUpdater = nullptr;
void Init::PreApplication() {
	sEntityHandler = new EntityHandler();
	sContentHandler = new Content();
	sGraphicsContext = new GraphicsContext();
	sUpdater = new Updater();
	sGraphicsContext->Init();
}

void Init::Release() {
	delete sEntityHandler;
	delete sUpdater;
	Content::Release();
	delete sContentHandler;
	sGraphicsContext->Release();
	delete sGraphicsContext;
}
