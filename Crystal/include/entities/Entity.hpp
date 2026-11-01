#pragma once
#include "entities/EntityHandler.hpp"
#include <entt/entt.hpp>

namespace Cry {
	class Entity {
	public:
		Entity();
		Entity(const entt::entity& entity);

		template<typename T, typename... Args>
		inline T& AddComponent(Args&&... args) {
			return EntityHandler::AddComponent<T>(mEntityID, std::forward(args) ... );
		}
		
		void Destroy();
		bool IsValid();

		operator const entt::entity() const;
		explicit operator const entt::entity();
	private:
		entt::entity mEntityID;
	};
}
