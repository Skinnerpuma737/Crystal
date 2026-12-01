#pragma once
#include <entt/entt.hpp>

namespace Cry {
	class ISystem;

	class EntityHandler {
	public:
		EntityHandler();
		virtual ~EntityHandler();

		template<typename T, typename... Args>
		inline static decltype(auto) AddComponent(
			const entt::entity& entity,
			Args&&... args) {
			return sEntityHandler->mRegistry.emplace<T>(
				entity,
				std::forward<Args>(args)...);
		}

		template<typename T>
		inline static void RemoveComponent(
			const entt::entity& entity) {
			sEntityHandler->mRegistry.remove<T>(entity);
		}

		template<typename T, typename... O, typename... E>
		inline static auto GetView(
			entt::exclude_t<E...> = entt::exclude_t{}) {
			return sEntityHandler->mRegistry.view<T, O..., E...>();
		}

		static void Update();
		static void FixedUpdate();

		static void AddSystem(
			std::unique_ptr<ISystem> system);

	private:
		friend class Entity;

		static entt::entity Create();
		static void         Destroy(
			const entt::entity& entity);
		static bool IsValid(
			const entt::entity& entity);

		entt::registry                        mRegistry;
		std::vector<std::unique_ptr<ISystem>> mSystems;
		static EntityHandler*                 sEntityHandler;
	};
} // namespace Cry
