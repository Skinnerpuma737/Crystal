#pragma once
#include "Timing.hpp"
namespace Cry {
	class IUpdate {
		IUpdate() {
			Updater::Add(this);
		}
		virtual ~IUpdate() {
			Updater::Remove(this);
		}
		virtual void Update() = 0;
	};
}
