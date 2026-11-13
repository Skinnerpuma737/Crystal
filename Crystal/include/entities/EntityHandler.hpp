#pragma once
#include <entt/entt.hpp>

namespace Cry {
	class EntityHandler {
	public:
		EntityHandler();
		virtual ~EntityHandler();
	
		template<typename T, typename... Args>
		static inline auto AddComponent(const entt::entity& entity, Args&&... args) {
			return sEntityHandler->mRegistry.emplace<T>(entity, std::forward<Args>(args) ...);
		}

		template<typename T>
		static inline void RemoveComponent(const entt::entity& entity) {
			sEntityHandler->mRegistry.remove<T>(entity);
		}

		template <typename T, typename... O, typename... E>
		static inline auto GetView(entt::exclude_t<E...> = entt::exclude_t{}) {
			return sEntityHandler->mRegistry.view<T, O..., E...>();	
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
