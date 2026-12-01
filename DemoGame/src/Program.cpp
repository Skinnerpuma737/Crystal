#include <EntryPoint.hpp>
#include "Main.hpp"

Cry::Application* Cry::CreateApplication() {
	return new Main();
}
