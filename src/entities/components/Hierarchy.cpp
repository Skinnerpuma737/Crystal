#include "entities/components/Hierarchy.hpp"
#include "entt/entity/entity.hpp"

using namespace Cry;

HierarchyNode::HierarchyNode(const Entity& thisEntity) {
	mThisEntity = thisEntity;
	mThisEntity.AddComponent<RootNode>();
}

const bool HierarchyNode::HasParent() const {
	return mParent.IsValid();
}

void HierarchyNode::SetParent(const Entity& parent) {
	auto hView = EntityHandler::GetView<HierarchyNode>();
	auto rView = EntityHandler::GetView<RootNode>();

	if (parent.IsValid()) {
		Entity cur = parent;
		while (true) {
			if (cur == mThisEntity)
				return;
			HierarchyNode node = hView.get<HierarchyNode>(cur);	
			

			if (!node.HasParent())
				break;
			cur = node.GetParent();
			
		}
	}

	if (HasParent()) {
		HierarchyNode& node = hView.get<HierarchyNode>(mParent);
		node.mChildren.erase(std::find(node.mChildren.begin(),node.mChildren.end(), parent));
	}
	mParent = parent;
	if (HasParent()) {
		HierarchyNode& node = hView.get<HierarchyNode>(mParent);
		node.mChildren.push_back(mThisEntity);

		if (rView.contains(mThisEntity)) {
			mThisEntity.RemoveComponent<RootNode>();
		}
	}
	else if(!rView.contains(mThisEntity)) {
		mThisEntity.AddComponent<RootNode>();
	}
}

const Entity& HierarchyNode::GetParent() const {
	return mParent;
}

const std::vector<Entity>& HierarchyNode::GetChildren() const {
	return mChildren;
}
