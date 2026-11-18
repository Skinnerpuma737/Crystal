#include "Application.hpp"
#include "EntryPoint.hpp"
#include "entities/EntityHandler.hpp"
#include "rendering/resources/Shader.hpp"
#include "rendering/resources/Texture.hpp"
#include "rendering/Sprite.hpp"
#include "rendering/Renderer2D.hpp"
#include "entities/Entity.hpp"
#include "Content.hpp"
#include "input/Input.hpp"
#include "iostream"
#include "entities/components/Transform.hpp"
class Main : public Cry::Application {
public:
	Cry::Renderer2D* mRenderer = nullptr;
	void Start() override {
		Cry::Content::CreatePackage("./Content", "./p1.pack");
		//Cry::Content::CreatePackage("./Core", "./Core.pack");
		Cry::Content::LoadPackageIndex("./Core.pack");
		Cry::Content::LoadPackageIndex("./p1.pack");

		mRenderer = new Cry::Renderer2D();
		Cry::Entity sprite;
		sprite.AddComponent<Cry::Transform>()
			.SetPosition({640.0f,360.0f, 1.0f})
			.SetScale({1,1,1})
			.SetRotation({0.8f,0.2f,0.0f});
		sprite.AddComponent<Cry::Sprite>()
			.SetTexture(Cry::Content::Load<Cry::Texture>("./Content/1.png",1))
			.SetVertexShader(Cry::Content::Load<Cry::Shader>("./Core/CoreSprite.vs"))
			.SetFragmentShader(Cry::Content::Load<Cry::Shader>("./Core/CoreSprite.fs"))
			.SetDimensions({256,256});



		std::cout << static_cast<int>(Cry::Keys::A) << std::endl;
	}
	void Update() override {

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
