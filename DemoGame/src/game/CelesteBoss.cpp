#include "game/CelesteBoss.hpp"

#include "Timing.hpp"
#include "effect/PolarSprite.hpp"
#include "entities/EntityHandler.hpp"
#include "entities/ISystem.hpp"
#include "entities/components/Transform.hpp"
#include "entt/entity/entity.hpp"
#include "glm/ext/quaternion_common.hpp"
#include "glm/gtc/constants.hpp"
#include "glm/trigonometric.hpp"
#include "rendering/Sprite.hpp"

#include <entities/Entity.hpp>

CelesteSystem::CelesteSystem() : Cry::ISystem(2) {}

void CelesteSystem::Update() {
	auto view = Cry::EntityHandler::GetView<Celeste, Cry::Sprite, Cry::Transform>();
	for (auto entity : view) {
		auto [boss, sprite, transform] = view.get<Celeste, Cry::Sprite, Cry::Transform>(entity);

		if (boss.mSpellSign == entt::null) {
			Cry::Entity spell;
			spell.AddComponent<Cry::Transform>().SetPosition({ 384, 650, 0 }).SetScale({ 3, 3, 3 });
			spell.AddComponent<Cry::Sprite>()
				.SetTexture(Cry::Content::Load<Cry::Texture>("./content:/spell.png"))
				.SetFragmentShader(Cry::Content::Load<Cry::Shader>("./shaders:/Circle.fs"))
				.SetDimensions({ 384, 384 })
				.SetDepth(-1);
			PolarSprite& sp = spell.AddComponent<PolarSprite>();
			sp.Instances = 16;
			sp.Width = 8;
			SpellSign& spS = spell.AddComponent<SpellSign>();
			spS.Hide = true;
			spS.Target = { 384, 650, 0 };
			boss.mSpellSign = spell;
			spS.Smoothing = 2;
		}

		if (boss.mBattleSign == entt::null) {
			Cry::Entity shootdown;
			shootdown.AddComponent<Cry::Transform>()
				.SetPosition({ 384, 650, 0 })
				.SetScale({ 3.25, 3.25, 3.25 })
				.SetRotation({ 0, 0, 0 });
			shootdown.AddComponent<Cry::Sprite>()
				.SetTexture(Cry::Content::Load<Cry::Texture>("./content:/shootdown.png"))
				.SetFragmentShader(Cry::Content::Load<Cry::Shader>("./shaders:/Circle.fs"))
				.SetDimensions({ 384, 384 })
				.SetDepth(0);
			PolarSprite& sp2 = shootdown.AddComponent<PolarSprite>();
			sp2.Instances = 16;
			sp2.Width = 8;

			BattleSign& bs = shootdown.AddComponent<BattleSign>();
			bs.Hide = true;
			bs.Target = { 384, 650, 0 };
			boss.mBattleSign = shootdown;
			bs.Smoothing = 2;
		}

		if (boss.mSpellBackground == entt::null) {
			Cry::Entity background;
			background.AddComponent<Cry::Transform>().SetPosition({ 384, 448, 0 });
			background.AddComponent<Cry::Sprite>()
				.SetTexture(Cry::Content::Load<Cry::Texture>("./content:/spellcard_background.png"))
				.SetDimensions({ 768, 896 })
				.SetDepth(-100)
				.SetTint({ 0.5, 0.5, 0.5, 0.0 });
			boss.mSpellBackground = background;
		}

		transform.SetPosition(glm::mix(boss.mPrevPosition, boss.Position, Cry::Time::InterpolationFactor()));
	}
}

float t = 0;

void CelesteSystem::FixedUpdate() {
	auto view = Cry::EntityHandler::GetView<Celeste, Cry::Sprite, Cry::Transform>();
	auto spellv = Cry::EntityHandler::GetView<SpellSign>();
	auto battlev = Cry::EntityHandler::GetView<BattleSign>();

	auto spritev = Cry::EntityHandler::GetView<Cry::Sprite>();
	t += Cry::Time::FixedTimestep();
	for (auto entity : view) {
		auto [boss, sprite, transform] = view.get<Celeste, Cry::Sprite, Cry::Transform>(entity);
		boss.mPrevPosition = boss.Position;

		if (boss.mBattleSign == entt::null || boss.mSpellSign == entt::null || boss.mSpellBackground == entt::null) {
			continue;
		}

		boss.Position = glm::vec3(384 + glm::sin(t) * 100, 650, 0);
		if (glm::cos(t) > 0) {
			sprite.SetSrcRect({ 0, 0, 128, 128 });
		} else {
			sprite.SetSrcRect({ 0, 0, -128, 128 });
		}

		SpellSign& spell = spellv.get<SpellSign>(boss.mSpellSign);
		BattleSign& battle = battlev.get<BattleSign>(boss.mBattleSign);
		Cry::Sprite& spellBackground = spritev.get<Cry::Sprite>(boss.mSpellBackground);
						

		spell.Target = boss.Position;
		battle.Target = boss.Position;

		if (t > glm::tau<float>() * 2 && t < glm::tau<float>() * 4) {
			boss.mAi = AiStage::SpellCard1;
		}
		else if (t > glm::tau<float>() * 4.0) {
			boss.mAi = AiStage::NonSpell1;
			spell.Capture = true;
			battle.Capture = true;
			t = 0;
		}

		glm::vec4 tint = spellBackground.GetTint();
		switch (boss.mAi) {
		case AiStage::NonSpell1:
			tint.a -= (tint.a > 0 ? Cry::Time::FixedTimestep() : 0);
			break;
		case AiStage::SpellCard1:
			spell.Hide = false;
			battle.Hide = false;
			tint.a += (tint.a < 1 ? Cry::Time::FixedTimestep() : 0);
			break;
		}
		spellBackground.SetTint(tint);
	}
}
