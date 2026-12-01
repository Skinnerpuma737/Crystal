#pragma once
#include "entities/EntityHandler.hpp"

#include <entt/entt.hpp>

namespace Cry {
	class Entity {
	public:
		Entity();
		Entity(
			const entt::entity& entity);

		template<typename T, typename... Args>
		inline decltype(auto) AddComponent(
			Args&&... args) {
			return EntityHandler::AddComponent<T>(mEntityID,
												  std::forward<Args>(args)...);
		}

		template<typename T>
		inline void RemoveComponent() {
			EntityHandler::RemoveComponent<T>(mEntityID);
		}

		void Destroy();
		void SetEnabled(
			const bool& val);

		void SetParent(
			const Entity& parent) const;
		const Entity&              GetParent() const;
		const bool                 HasParent() const;
		const std::vector<Entity>& GetChildren() const;

		bool                       IsEnabled();
		bool                       IsValid() const;

		const bool                 operator ==(
			Entity& rhs);
				 operator const entt::entity() const;
		explicit operator const entt::entity();

	private:
		entt::entity mEntityID;
	};
} // namespace Cry
