#include "entities/Entity.hpp"
#include "entities/EntityHandler.hpp"
#include "entities/EntityInfo.hpp"
#include "entities/components/Hierarchy.hpp"
#include "entities/components/Transform.hpp"
#include "entt/entity/fwd.hpp"
using namespace Cry;

Entity::Entity() {
	mEntityID = EntityHandler::Create();
	AddComponent<EntityInfo>();
	AddComponent<HierarchyNode>(Entity(mEntityID));
}

Entity::Entity(const entt::entity& entity) {
	mEntityID = entity;
}

void Entity::Destroy() {
	if (!IsValid())
		return;
	auto view = EntityHandler::GetView<HierarchyNode>();
	
	HierarchyNode& thisNode = view.get<HierarchyNode>(mEntityID);
	thisNode.SetParent(Entity(entt::entity{}));
	
	const std::vector<Entity>& children = thisNode.GetChildren();
	while (children.size()) {
		Entity child = children.front();
		child.Destroy();
	}

	EntityHandler::Destroy(mEntityID);
}

void Entity::SetEnabled(const bool &val) {
	if (!IsValid())
		return;
	EntityHandler::GetView<EntityInfo>().get<EntityInfo>(mEntityID).Enabled = val;
}

void Entity::SetParent(const Entity& parent) const {
	auto view = EntityHandler::GetView<HierarchyNode>();
	view.get<HierarchyNode>(mEntityID).SetParent(parent);
}

const Entity& Entity::GetParent() const {
	auto view = EntityHandler::GetView<HierarchyNode>();
	return view.get<HierarchyNode>(mEntityID).GetParent();
}

const bool Entity::HasParent() const {
	auto view = EntityHandler::GetView<HierarchyNode>();
	return view.get<HierarchyNode>(mEntityID).HasParent();
}

const std::vector<Entity>& Entity::GetChildren() const {
	auto view = EntityHandler::GetView<HierarchyNode>();
	return view.get<HierarchyNode>(mEntityID).GetChildren();
}

bool Entity::IsValid() const {
	return EntityHandler::IsValid(mEntityID);	
}

bool Entity::IsEnabled() {
	if (!IsValid())
		return false;
	return EntityHandler::GetView<EntityInfo>().get<EntityInfo>(mEntityID).Enabled;
}

const bool Entity::operator==(Entity& rhs) {
	return mEntityID == rhs.mEntityID; 
}

Entity::operator const entt::entity() const {
	return mEntityID;
}

Entity::operator const entt::entity() {
	return mEntityID;
}
