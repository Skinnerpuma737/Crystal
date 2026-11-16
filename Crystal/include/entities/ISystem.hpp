#pragma once

#include "entities/EntityHandler.hpp"
#include "generic/RefCounter.hpp"
namespace Cry {
	class ISystem {
	public:
		ISystem(const int& executionPriority = 0) : mExecutionPriority(executionPriority) {
			EntityHandler::AddSystem(this);
		}
		virtual ~ISystem() {
			if (mReferenceCounter.GetReferenceCount() > 1)
				return;
			EntityHandler::RemoveSystem(this);
		}
		virtual void Update() = 0;
		virtual void FixedUpdate() = 0;
	private:
		friend class EntityHandler;
		int mExecutionPriority;
		RefCounter mReferenceCounter;
	};
}
