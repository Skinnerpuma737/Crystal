#include "entities/systems/TransformSystem.hpp"
#include "entities/Entity.hpp"
#include "entities/components/Hierarchy.hpp"
#include "entities/components/Transform.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/fwd.hpp"
#define GLM_ENABLE_EXPERIMENTAL
#include "glm/gtx/quaternion.hpp"
using namespace Cry;

void TransformSystem::Update() {
	auto tView = EntityHandler::GetView<Transform,HierarchyNode>();
	for (Entity entity : tView) {
		Transform& start = tView.get<Transform>(entity);
		if (!start.mDirty)
			continue;
		Entity root = entity;
		while (true) {
			auto [transform, node] = tView.get<Transform, HierarchyNode>(root);
			if (!node.HasParent())
				break;
			if (!tView.contains(node.GetParent()))
				break;
			root = node.GetParent();
		}

		auto createTransform = [](Transform& t) {
			glm::mat4x4 mat = glm::translate(glm::mat4x4(1), t.mPosition);
			mat *= glm::toMat4(glm::quat(t.mRotation));
			mat = glm::scale(mat, t.mScale);
			return mat;
		};

		std::vector<Entity> cascading;
		cascading.push_back(root);
		Transform& t = tView.get<Transform>(root);
		t.mTransform = createTransform(t);
		for (std::size_t i = 0; i < cascading.size(); i++) {
			auto [pTransform, pNode] = tView.get<Transform,HierarchyNode>(entity);
			pTransform.mDirty = false;
			for (const Entity& child : pNode.GetChildren()) {
				if (!tView.contains(child))
					continue;
				Transform& cTransform = tView.get<Transform>(child);
				cTransform.mTransform = pTransform.mTransform * createTransform(cTransform);
				cascading.push_back(child);
			}
		}


	}
}

void TransformSystem::FixedUpdate() {

}
