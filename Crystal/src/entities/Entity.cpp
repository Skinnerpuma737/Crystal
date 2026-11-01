#include "entities/Entity.hpp"
#include "entities/EntityHandler.hpp"
#include "entt/entity/fwd.hpp"
using namespace Cry;

Entity::Entity() {
	mEntityID = EntityHandler::Create();
}

Entity::Entity(const entt::entity& entity) {
	mEntityID = entity;
}

void Entity::Destroy() {
	EntityHandler::Destroy(mEntityID);
}

bool Entity::IsValid() {
	return EntityHandler::IsValid(mEntityID);	
}

Entity::operator const entt::entity() const {
	return mEntityID;
}

Entity::operator const entt::entity() {
	return mEntityID;
}
