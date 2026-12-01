#include "Main.hpp"

#include "Timing.hpp"
#include "effect/PolarSprite.hpp"
#include "effect/Scrolling.hpp"
#include "entities/Entity.hpp"
#include "entities/EntityHandler.hpp"
#include "game/CelesteBoss.hpp"
#include "rendering/RenderPass.hpp"

#include <Content.hpp>
#include <entities/components/Transform.hpp>
#include <input/Input.hpp>
#include <memory>
#include <rendering/GraphicsContext.hpp>
#include <rendering/Sprite.hpp>

Main::Main() {}

void Main::Start() {
	// Cry::Content::CreatePackage("./res/core", "./core.pack");
	Cry::Content::CreatePackage("./res/shaders", "./shaders.pack");
	Cry::Content::CreatePackage("./res/content", "./content.pack");
	Cry::Content::LoadPackageIndex("./shaders.pack");
	Cry::Content::LoadPackageIndex("./content.pack");
	mRenderer.AddRenderLayer(std::move(std::make_unique<PolarShaderLayer>()));
	Cry::EntityHandler::AddSystem(std::move(std::make_unique<SpellSignSystem>()));
	Cry::EntityHandler::AddSystem(std::move(std::make_unique<CelesteSystem>()));
	Cry::EntityHandler::AddSystem(std::move(std::make_unique<ScrollingSystem>()));
	Cry::Entity enemy;
	enemy.AddComponent<Cry::Transform>().SetPosition({ 384, 650, 0 }).SetScale({ 2, 2, 2 });
	enemy.AddComponent<Cry::Sprite>()
		.SetTexture(Cry::Content::Load<Cry::Texture>("./content:/celeste.png"))
		.SetDimensions({ 128, 128 });
	enemy.AddComponent<Celeste>().Position = { 384, 650, 0 };

	Cry::Entity background;
	background.AddComponent<Cry::Transform>().SetPosition({ 384, 448, 0 });
	background.AddComponent<Cry::Sprite>()
		.SetTexture(Cry::Content::Load<Cry::Texture>("./content:/spellcard_background.png"))
		.SetDimensions({ 768, 896 })
		.SetDepth(-100)
		.SetTint({ 0.5, 0.5, 0.5, 1.0 });
	background.SetEnabled(false);
	Cry::Entity spellbar;
	spellbar.AddComponent<Cry::Transform>().SetPosition(glm::vec3{ 768, 896, 0 } - glm::vec3{ 150, 64, 0 });
	spellbar.AddComponent<Cry::Sprite>()
		.SetTexture(Cry::Content::Load<Cry::Texture>("./content:/spell_bar.png"))
		.SetDimensions({ 300, 64 })
		.SetDepth(1000);
	{
		Cry::Entity b1;
		b1.AddComponent<Cry::Transform>().SetScale({ 3, 3, 3 }).SetPosition({384,0,0});
		b1.AddComponent<Cry::Sprite>()
			.SetTexture(Cry::Content::Load<Cry::Texture>("./content:/back1.png"))
			.SetDimensions({ 768, 896 })
			.SetSrcRect({ 0, 0, 2304, 2688 })
			.SetDepth(-200);
		Scrolling& b1s = b1.AddComponent<Scrolling>();
		b1s.Velocity = { 0, -50 };
		b1s.Loop = { 768, 896 };
	}
	{
		Cry::Entity b1;
		b1.AddComponent<Cry::Transform>().SetScale({ 3, 3, 3 }).SetPosition({384,0,0});
		b1.AddComponent<Cry::Sprite>()
			.SetTexture(Cry::Content::Load<Cry::Texture>("./content:/back2.png"))
			.SetDimensions({ 768, 896 })
			.SetSrcRect({ 0, 0, 2304, 2688 })
			.SetDepth(-199);
		Scrolling& b1s = b1.AddComponent<Scrolling>();
		b1s.Velocity = { 0, -70 };
		b1s.Loop = { 768*2, 896 };
	}
	{
		Cry::Entity b1;
		b1.AddComponent<Cry::Transform>().SetScale({ 3, 3, 3 }).SetPosition({384,0,0});
		b1.AddComponent<Cry::Sprite>()
			.SetTexture(Cry::Content::Load<Cry::Texture>("./content:/back3.png"))
			.SetDimensions({ 768, 896 })
			.SetSrcRect({ 0, 0, 2304, 2688 })
			.SetDepth(-198);
		Scrolling& b1s = b1.AddComponent<Scrolling>();
		b1s.Velocity = { -20, -200 };
		b1s.Loop = { 768, 896 };
	}
}

void Main::Update() {
	// Cry::GraphicsContext::GetGraphicsContextPtr()->SetWindowSize(10, 960);
}

void Main::FixedUpdate() {}

void Main::Render() {
	mRenderer.Render();
}

void Main::Exit() {}
