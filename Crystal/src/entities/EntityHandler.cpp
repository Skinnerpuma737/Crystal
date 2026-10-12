#include "entities/EntityHandler.hpp"
using namespace Cry;

EntityHandler* EntityHandler::sEntityHandler = nullptr;

EntityHandler::EntityHandler() {
	if (!sEntityHandler) {
		sEntityHandler = this;
		return;
	}
	delete this;
}

EntityHandler::~EntityHandler() {
	if (sEntityHandler == this)
		sEntityHandler = nullptr;
}

entt::entity EntityHandler::Create() {
	return sEntityHandler->mRegistry.create();
}

void EntityHandler::Destroy(const entt::entity& entity) {
	sEntityHandler->mRegistry.destroy(entity);
}
