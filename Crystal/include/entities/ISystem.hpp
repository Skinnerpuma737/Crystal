#pragma once

#include "entities/EntityHandler.hpp"
#include "generic/RefCounter.hpp"

namespace Cry {
	class ISystem {
	public:
		ISystem(
			const int& executionPriority) {
			mExecutionPriority = executionPriority;
		}

		virtual ~ISystem()         = default;
		virtual void Update()      = 0;
		virtual void FixedUpdate() = 0;

	private:
		friend class EntityHandler;
		int mExecutionPriority = 0;
	};
} // namespace Cry
