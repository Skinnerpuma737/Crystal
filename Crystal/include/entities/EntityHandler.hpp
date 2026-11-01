#pragma once
#include <entt/entt.hpp>

namespace Cry {
	class EntityHandler {
	public:
		EntityHandler();
		virtual ~EntityHandler();
	
		template<typename T, typename... Args>
		static inline T& AddComponent(const entt::entity& entity, Args&&... args) {
			return sEntityHandler->mRegistry.emplace<T>(entity, std::forward(args) ...);
		}

		template <typename... T>
		static inline auto GetView() {
			return sEntityHandler->mRegistry.view<T...>();	
		}
	private:
		friend class Entity;
	
		static entt::entity Create();
		static void Destroy(const entt::entity& entity);
		static bool IsValid(const entt::entity& entity);


		entt::registry mRegistry;
		static EntityHandler* sEntityHandler;
	};
}
