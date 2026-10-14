#pragma once
#include "entities/EntityHandler.hpp"
#include <entt/entt.hpp>

namespace Cry {
	class Entity {
	public:
		Entity();

		template<typename T, typename... Args>
		inline void AddComponent(Args&&... args) {
			EntityHandler::AddComponent<T>(mEntityID, std::forward(args) ... );
		}
		
		void Destroy();

		explicit operator entt::entity();
	private:
		entt::entity mEntityID;
	};
}
