#include "Application.hpp"
#include "EntryPoint.hpp"

class Main : public Cry::Application {
public:

};

Cry::Application* Cry::CreateApplication() {
	return new Main();
}