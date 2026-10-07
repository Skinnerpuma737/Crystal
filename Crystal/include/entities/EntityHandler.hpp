#pragma once
#include <entt/entt.hpp>

namespace Cry {
	class EntityHandler {
	public:
		EntityHandler();
		virtual ~EntityHandler();
	private:

		entt::registry mRegistry;
		static EntityHandler* sEntityHandler;
	};
}