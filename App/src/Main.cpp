#include "Application.hpp"
#include "EntryPoint.hpp"
#include "entities/EntityHandler.hpp"
#include "glm/trigonometric.hpp"
#include "rendering/RenderPass.hpp"
#include "rendering/resources/Buffer.hpp"
#include "rendering/resources/Shader.hpp"
#include "rendering/resources/Texture.hpp"
#include "rendering/Sprite.hpp"
#include "rendering/Renderer2D.hpp"
#include "entities/Entity.hpp"
#include "Content.hpp"
#include "input/Input.hpp"
#include "iostream"
#include "entities/components/Transform.hpp"
#include <cstdint>
#include "Timing.hpp"
#include <vector>
struct TestComponent {
	float Width{1};
	float Sector{1};
	std::uint32_t Instances{1};
};
class TestShaderLayer : public Cry::Renderer2D::IRenderLayer {
public:
	TestShaderLayer() : 
		Cry::Renderer2D::IRenderLayer(
				Cry::Content::Load<Cry::Shader>("./content:/Circle.fs"),
				Cry::Content::Load<Cry::Shader>("./core:/CoreSprite.vs")
				) {

		}
protected:
	virtual void CreateRenderData(const std::vector<Cry::Entity>& sprites) {
		auto view = Cry::EntityHandler::GetView<Cry::Sprite,TestComponent>();
		mData.clear();
		for (auto& sprite : sprites) {
			if (!view.contains(sprite))
				continue;
			TestComponent& component = view.get<TestComponent>(sprite);
			mData.push_back({
					.Width = component.Width,
					.Sector = component.Sector,
					.Instances = component.Instances,
					});
		}
	}

	virtual void UpdateRenderData(const std::vector<Cry::Entity>& sprites) {
		auto view = Cry::EntityHandler::GetView<Cry::Sprite,TestComponent>();
		std::size_t index{0};
		for (auto& sprite : sprites) {
			if (!view.contains(sprite))
				continue;
			TestComponent& component = view.get<TestComponent>(sprite);
			Data& data = mData[index++];
			data.Width = component.Width;
			data.Sector = component.Sector;
			data.Instances = component.Instances;
		}
		if (mData.size())
			mDataBuffer.CopyData(mData.data(),mData.size()*sizeof(Data),0,true);
	}

	virtual void BindRenderData(Cry::RenderPass& renderPass) {
		renderPass.BindUniformBuffer(Cry::ShaderType::Fragment, mDataBuffer, 0);	
	}

private:
	struct Data {
		float Width;
		float Sector;
		std::uint32_t Instances;
		float Padding;
	};
	std::vector<Data> mData{};
	Cry::Buffer mDataBuffer{sizeof(Data),Cry::BufferType::Uniform};

};
class Main : public Cry::Application {
public:
	Cry::Renderer2D* mRenderer = nullptr;
	void Start() override {
		Cry::Content::CreatePackage("./Content/", "./content.pack");
		Cry::Content::CreatePackage("./Core", "./core.pack");
		Cry::Content::LoadPackageIndex("./core.pack");
		Cry::Content::LoadPackageIndex("./content.pack");

		mRenderer = new Cry::Renderer2D(1280,720);
		mRenderer->AddRenderLayer(std::move(std::make_unique<TestShaderLayer>()));

		Cry::Entity sprite;
		sprite.AddComponent<Cry::Transform>()
			.SetPosition({640.0f,360.0f, 1.0f})
			.SetScale({2,2,2})
			.SetRotation({0.0f,0.0f,0.0f});
		sprite.AddComponent<Cry::Sprite>()
			.SetTexture(Cry::Content::Load<Cry::Texture>("./content:/Spell.png"))
			.SetVertexShader(Cry::Content::Load<Cry::Shader>("./core:/CoreSprite.vs"))
			.SetFragmentShader(Cry::Content::Load<Cry::Shader>("./content:/Circle.fs"))
			.SetDimensions({256,256});
		TestComponent& test = sprite.AddComponent<TestComponent>();
		test.Instances = 8;
		test.Width = 0;

		

		std::cout << static_cast<int>(Cry::Keys::A) << std::endl;
	}
	void Update() override {
		auto view = Cry::EntityHandler::GetView<TestComponent,Cry::Transform>();
		for (Cry::Entity entity : view) {
			auto [test, transform] = view.get<TestComponent, Cry::Transform>(entity);
			test.Width += (7 - test.Width) * 0.1 * Cry::Time::DeltaTime();
			transform.SetRotation(transform.GetRotation() - glm::vec3(0,0,Cry::Time::DeltaTime()*2));
			//transform.SetRotation(glm::vec3(glm::sin(transform.GetRotation().z),glm::sin(transform.GetRotation().z),transform.GetRotation().z));
		}
	}

	void Render() override {
		mRenderer->Render();
	}

	void Exit() override {
		delete mRenderer;
	}
		
};

Cry::Application* Cry::CreateApplication() {
	return new Main();
}
