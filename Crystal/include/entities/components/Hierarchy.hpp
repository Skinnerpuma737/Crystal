#pragma once

#include "entities/Entity.hpp"
#include "entt/entity/entity.hpp"

#include <vector>

namespace Cry {
	struct RootNode {};

	struct HierarchyNode {
	public:
		HierarchyNode(
			const Entity& thisEntity);
		const bool HasParent() const;
		void       SetParent(
			const Entity& parent);
		const Entity&              GetParent() const;

		const std::vector<Entity>& GetChildren() const;

	private:
		Entity mThisEntity = Entity(static_cast<entt::entity>(entt::null));
		Entity mParent     = Entity(static_cast<entt::entity>(entt::null));
		std::vector<Entity> mChildren;
	};
} // namespace Cry
