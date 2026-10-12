#include "entities/Entity.hpp"
#include "entities/EntityHandler.hpp"
using namespace Cry;

Entity::Entity() {
	mEntityID = EntityHandler::Create();
}

void Entity::Destroy() {
	EntityHandler::Destroy(mEntityID);
}

Entity::operator entt::entity() {
	return mEntityID;
}
