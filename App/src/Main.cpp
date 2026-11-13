#include "Application.hpp"
#include "EntryPoint.hpp"
#include "entities/EntityHandler.hpp"
#include "rendering/resources/Shader.hpp"
#include "rendering/resources/Texture.hpp"
#include "rendering/Sprite.hpp"
#include "rendering/Renderer2D.hpp"
#include "entities/Entity.hpp"
#include "Content.hpp"
#include "Timing.hpp"
#include "input/Input.hpp"
#include "iostream"
#include "entities/View.hpp"
#include "entities/EntityInfo.hpp"
class Main : public Cry::Application {
public:	
	Cry::Renderer2D* mRenderer = nullptr;
	void Start() override {
		Cry::Content::CreatePackage("./Content", "./p1.pack");
		Cry::Content::LoadPackageIndex("./p1.pack");

		mRenderer = new Cry::Renderer2D();
		Cry::Entity sprite;
		sprite.AddComponent<Cry::Sprite>()
			.SetTexture(Cry::Content::Load<Cry::Texture>("./Content/1.png"))
			.SetVertexShader(Cry::Content::Load<Cry::Shader>("./Content/CoreSprite.vs"))
			.SetFragmentShader(Cry::Content::Load<Cry::Shader>("./Content/CoreSprite.fs"))
			.SetPosition({640.0f,360.0f})
			.SetScale({1280.0f,720.0f})
			.SetSrcRect({0.0f,0.0f,128.0f,128.0f});

		for (int i = 0; i < 75; i++){
			Cry::Entity sprite2;
			sprite2.AddComponent<Cry::Sprite>()
				.SetTexture(Cry::Content::Load<Cry::Texture>("./Content/1.png"))
				.SetVertexShader(Cry::Content::Load<Cry::Shader>("./Content/CoreSprite.vs"))
				.SetFragmentShader(Cry::Content::Load<Cry::Shader>("./Content/CoreSprite.fs"))
				.SetPosition({100.0f + 25.0f*i,400.0f})
				.SetRotation(i*0.25f)
				.SetDepth(1+i);
		}
		sprite.SetEnabled(true);
		std::cout << static_cast<int>(Cry::Keys::A) << std::endl;
	}
	void Update() override {
		auto view = Cry::EntityHandler::GetView<Cry::Sprite>();
		for (Cry::Entity entity : view) {
			Cry::Sprite& sp = view.get<Cry::Sprite>(entity);
			//sp.SetRotation(sp.GetRotation() + Cry::Time::DeltaTime()*0.5f);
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
