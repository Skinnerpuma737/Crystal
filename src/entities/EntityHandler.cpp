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
	for (auto& system : sEntityHandler->mSystems) {
		system->Update();
	}
}

void EntityHandler::FixedUpdate() {
	for (auto& system : sEntityHandler->mSystems) {
		system->FixedUpdate();
	}
}

void EntityHandler::AddSystem(std::unique_ptr<ISystem> system) {
	std::vector<std::unique_ptr<ISystem>>& systems = sEntityHandler->mSystems;
	systems.push_back(std::move(system));
	std::sort(systems.begin(), systems.end(), [](auto& lhs, auto& rhs) {
			return lhs->mExecutionPriority < rhs->mExecutionPriority;
			});
}
