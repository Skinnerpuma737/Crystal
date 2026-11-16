#include "entities/EntityHandler.hpp"
#include "entities/ISystem.hpp"
#include <execution>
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
	//mRegistry.clear();
	if (sEntityHandler == this)
		sEntityHandler = nullptr;
}

entt::entity EntityHandler::Create() {
	return sEntityHandler->mRegistry.create();
}

void EntityHandler::Destroy(const entt::entity& entity) {
	sEntityHandler->mRegistry.destroy(entity);
}

bool EntityHandler::IsValid(const entt::entity& entity) {
	return sEntityHandler->mRegistry.valid(entity);
}

void EntityHandler::Update() {
	for (ISystem*& system : sEntityHandler->mSystems) {
		system->Update();
	}
}

void EntityHandler::AddSystem(ISystem* system) {
	std::vector<ISystem*>& systems = sEntityHandler->mSystems;
	systems.push_back(system);
	std::sort(systems.begin(), systems.end(), [](auto& lhs, auto& rhs) {
			return lhs->mExecutionPriority < rhs->mExecutionPriority;
			});
}

void EntityHandler::RemoveSystem(ISystem* system) {
	std::vector<ISystem*>& systems = sEntityHandler->sEntityHandler->mSystems;
	systems.erase(std::find(systems.begin(), systems.end(), system));
}
