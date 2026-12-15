#include "Init.hpp"

#include "Content.hpp"
#include "Timing.hpp"
#include "entities/EntityHandler.hpp"
#include "rendering/GraphicsContext.hpp"

using namespace Cry;

EntityHandler* Init::sEntityHandler = nullptr;
Content* Init::sContentHandler = nullptr;
GraphicsContext* Init::sGraphicsContext = nullptr;

void Init::PreApplication() {
	sEntityHandler = new EntityHandler();
	sContentHandler = new Content();
	sGraphicsContext = new GraphicsContext();
	sGraphicsContext->Init();
	Content::LoadPackageIndex("./core.pack");
}

void Init::Release() {
	delete sEntityHandler;
	Content::Release();
	delete sContentHandler;
	sGraphicsContext->Release();
	delete sGraphicsContext;
}
