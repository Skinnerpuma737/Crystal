#include "Application.hpp"
#include "EntryPoint.hpp"
#include "rendering/RenderPass.hpp"
class Main : public Cry::Application {
public:
	Cry::RenderPass* test;
	void Start() override {
		test = new Cry::RenderPass();
	}
	void Render() override {
		test->Begin();
		test->End();
	}
};

Cry::Application* Cry::CreateApplication() {
	return new Main();
}