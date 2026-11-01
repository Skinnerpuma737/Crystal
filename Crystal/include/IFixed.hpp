#pragma once
#include "Timing.hpp"
namespace Cry {
	class IFixed {
		IFixed() {
			Updater::Add(this);
		}
		virtual ~IFixed() {
			Updater::Remove(this);
		}
		virtual void FixedUpdate() = 0;
	};
}
