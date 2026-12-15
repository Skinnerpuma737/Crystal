#pragma once

#include "entities/ISystem.hpp"

namespace Cry {
	class TransformSystem : public ISystem {
	public:
		TransformSystem() : ISystem(0) {}

		virtual void Update() override;
		virtual void FixedUpdate() override;

	private:
	};
} // namespace Cry
