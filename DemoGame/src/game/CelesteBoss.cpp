#include "game/CelesteBoss.hpp"

#include "Timing.hpp"
#include "effect/PolarSprite.hpp"
#include "entities/EntityHandler.hpp"
#include "entities/ISystem.hpp"
#include "entities/components/Transform.hpp"
#include "entt/entity/entity.hpp"
#include "game/Bullet.hpp"
#include "glm/exponential.hpp"
#include "glm/ext/quaternion_common.hpp"
#include "glm/gtc/constants.hpp"
#include "glm/trigonometric.hpp"
#include "input/Input.hpp"
#include "rendering/Sprite.hpp"

#include <entities/Entity.hpp>
#include <math/Random.hpp>
#include <stdexcept>

CelesteSystem::CelesteSystem() : Cry::ISystem(2) {}

void CelesteSystem::Update() {
	auto view = Cry::EntityHandler::GetView<Celeste, Cry::Sprite, Cry::Transform>();
	auto transformView = Cry::EntityHandler::GetView<Cry::Transform>();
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
		if (boss.mPortrait == entt::null) {
			Cry::Entity portrait;
			portrait.AddComponent<Cry::Transform>().SetPosition({ -2000, -2000, 0 });
			portrait.AddComponent<Cry::Sprite>()
				.SetTexture(Cry::Content::Load<Cry::Texture>("./content:/portrait.png"))
				.SetDimensions({ 1135, 1135 })
				.SetDepth(-99)
				.SetTint({ 0.5, 0.5, 0.5, 0.5 });
			boss.mPortrait = portrait;
		}

		transform.SetPosition(glm::mix(boss.mPrevPosition, boss.Position, Cry::Time::InterpolationFactor()));
		boss.mAnimationTimer += Cry::Time::DeltaTime();
		switch (boss.mSpritePose) {
		case SpritePose::Standing: {

			if (sprite.GetSrcRect().y > 0) {
				if (boss.mAnimationTimer < 0.1F) {
					break;
				}
				boss.mAnimationTimer = 0;
				if (sprite.GetSrcRect().x > 0) {
					sprite.SetSrcRect({ 0, 256, 256, 256 });
					break;
				}
				sprite.SetSrcRect({ 0, 0, 256, 256 });
			}
			boss.mAnimationTimer = 0;
			float xDirection = boss.Position.x - boss.mPrevPosition.x;
			if (xDirection > 0.4) {
				sprite.SetSrcRect({ 512, 0, 256, 256 });
			} else if (xDirection < -0.4) {
				sprite.SetSrcRect({ 256, 0, 256, 256 });
			} else {
				sprite.SetSrcRect({ 0, 0, 256, 256 });
			}
		} break;
		case SpritePose::Attacking: {
			if (boss.mAnimationTimer < 0.1F) {
				break;
			}
			boss.mAnimationTimer = 0;
			if (sprite.GetSrcRect().y < 256) {
				sprite.SetSrcRect({ 0, 256, 256, 256 });
				break;
			}
			sprite.SetSrcRect({ 256, 256, 256, 256 });
		} break;
		}

		boss.mPortraitTimer += Cry::Time::DeltaTime() * 0.7;
		Cry::Transform& portrait = transformView.get<Cry::Transform>(boss.mPortrait);
		auto easing = [](const float& t) {
			return 0.5F + (64 * glm::pow(t - 0.5, 7));
		};
		if (boss.mPortraitTimer > 1) {
			boss.mPortraitTimer = 1;
		}
		portrait.SetPosition(
			glm::mix(glm::vec3{ 1384, 1498, 0 }, glm::vec3{ -616, -502, 0 }, easing(boss.mPortraitTimer)));
	}
}

float t = 0;
int counter = 0;

void CelesteSystem::FixedUpdate() {
	auto view = Cry::EntityHandler::GetView<Celeste, Cry::Sprite, Cry::Transform>();
	auto spellv = Cry::EntityHandler::GetView<SpellSign>();
	auto battlev = Cry::EntityHandler::GetView<BattleSign>();

	auto spritev = Cry::EntityHandler::GetView<Cry::Sprite>();

	auto bView = Cry::EntityHandler::GetView<Bullet>();
	counter++;
	auto GetBullet = [&]() -> Bullet& {
		for (auto entity : bView) {
			Bullet& bullet = bView.get<Bullet>(entity);
			if (bullet.Enabled) {
				continue;
			}
			bullet.Fade = 3;
			bullet.Enabled = true;
			bullet.Type = 0;
			bullet.Color = 0;
			bullet.Ai = BulletAI::Straight;
			return bullet;
		}
		throw std::runtime_error("out of bullets");
	};

	auto ChooseTarget = [](const glm::vec3 current, const glm::vec3& target) {
		float jumpLength = Cry::Random::GetFloat(50, 250);

		glm::vec3 dir = { (current.x < target.x) * 2 - 1, Cry::Random::GetFloat(-1.0, 1.0), 0 };
		dir = glm::normalize(dir) * jumpLength;

		if (current.x + dir.x < 64 || current.x + dir.x > 704) {
			dir.x = -dir.x;
		}

		if (current.y + dir.y < 650) {
			dir.y = glm::abs(dir.y);
		}
		if (current.y + dir.y > 832) {
			dir.y = -dir.y;
		}

		return current + dir;
	};

	constexpr glm::vec2 UMBRELLA{ 20, -100 };
	constexpr glm::vec2 HAND{100,-20};

	t += Cry::Time::FixedTimestep();
	for (auto entity : view) {
		auto [boss, sprite, transform] = view.get<Celeste, Cry::Sprite, Cry::Transform>(entity);
		boss.mPrevPosition = boss.Position;

		if (boss.mBattleSign == entt::null ||
			boss.mSpellSign == entt::null ||
			boss.mSpellBackground == entt::null ||
			boss.mPortrait == entt::null) {
			continue;
		}

		// boss.Position = glm::vec3(384 + glm::sin(t) * 100, 650, 0);
		boss.mCounter++;
		boss.Position = glm::mix(boss.Position, boss.Target, Cry::Time::FixedTimestep());

		SpellSign& spell = spellv.get<SpellSign>(boss.mSpellSign);
		BattleSign& battle = battlev.get<BattleSign>(boss.mBattleSign);
		Cry::Sprite& spellBackground = spritev.get<Cry::Sprite>(boss.mSpellBackground);

		spell.Target = boss.Position;
		battle.Target = boss.Position;

		/*if (t > glm::tau<float>() * 2 && t < glm::tau<float>() * 4) {
			if (boss.mAi == AiStage::NonSpell1) {
				boss.mPortraitTimer = 0;
			}
			boss.mAi = AiStage::SpellCard1;

		} else if (t > glm::tau<float>() * 4.0) {
			boss.mAi = AiStage::NonSpell1;
			spell.Capture = true;
			battle.Capture = true;
			t = 0;
		}*/

		/*if (t > 0) {
			boss.mPortraitTimer = 0;
			boss.mCounter = -100;
			t = 0;
		}*/

		if (Cry::Input::IsKeyPressed(Cry::Keys::A)) {
			boss.mAi = static_cast<AiStage>(static_cast<int>(boss.mAi) + 1);
			boss.mCounter = -100;
			boss.mPortraitTimer = 0;
			boss.mSpritePose = SpritePose::Standing;
		}

		glm::vec4 tint = spellBackground.GetTint();
		switch (boss.mAi) {
		case AiStage::NonSpell1:
			boss.mSpritePose = SpritePose::Standing;
			tint.a -= (tint.a > 0 ? Cry::Time::FixedTimestep() : 0);

			if (counter % 200 == 0) {
				counter = 0;
				boss.Target = ChooseTarget(boss.Position, { 384, 0, 0 });
			}

			if (counter % 6 == 0) {
				for (int i = 0; i < 6; i++) {
					float radians = (glm::tau<float>() / 6.0F) * i;
					radians += boss.mAi1;
					glm::vec2 dir = { glm::cos(radians), glm::sin(radians) };

					Bullet& bullet = GetBullet();
					bullet.Position =
						glm::vec2(boss.Position) + dir * glm::sin((counter / 200.0F) * glm::tau<float>()) * 200.0F;
					bullet.Velocity = dir * 150.0F * ((counter + 100) / 200.0F);
					bullet.Color = 3 + i;
					bullet.Scale = 0.5F;
				}

				boss.mAi1 += 0.1F;
			}

			break;
		case AiStage::SpellCard1:
			spell.Hide = false;
			battle.Hide = false;
			tint.a += (tint.a < 1 ? Cry::Time::FixedTimestep() : 0);

			if (boss.mCounter % 300 == 0) {
				boss.mSpritePose = SpritePose::Standing;
				boss.Target = ChooseTarget(boss.Position, { 384, 0, 0 });
				boss.mCounter = 0;
			}

			if (boss.mCounter < 100) {
				break;
			}

			if (boss.mCounter == 100) {
				boss.mSpritePose = SpritePose::Attacking;
				for (int i = 0; i < 128; i++) {
					float radians = (glm::tau<float>() / 16.0F) * i;
					radians += Cry::Random::GetFloat(-0.4, 0.4);
					glm::vec2 dir = { glm::cos(radians), glm::sin(radians) };

					Bullet& bullet = GetBullet();
					bullet.Position = glm::vec2(boss.Position) + UMBRELLA;
					bullet.Velocity = dir * Cry::Random::GetFloat(0.5, 1.5) * 150.0F;
					bullet.Color = i;
					bullet.Scale = 0.5F;
				}
			}

			if (boss.mCounter > 140 && boss.mCounter % 7 == 0) {
				for (int i = -3; i < 4; i++) {
					glm::vec2 dir = glm::normalize(glm::vec2(384, 0) - (glm::vec2(boss.Position) + UMBRELLA));
					float rad = glm::atan(dir.y, dir.x);
					rad += i * 0.4F + 0.1 * glm::sin(boss.mCounter / 49.0F * 3);
					dir = { glm::cos(rad), glm::sin(rad) };

					Bullet& bullet = GetBullet();
					bullet.Position = glm::vec2(boss.Position) + UMBRELLA;
					bullet.Velocity = dir * 400.0F;
					bullet.Color = 5;
					bullet.Type = 2;
					bullet.Scale = 0.5F;
				}
			}
			break;
		case AiStage::NonSpell2:
			tint.a -= (tint.a > 0 ? Cry::Time::FixedTimestep() : 0);

			if (boss.mCounter % 200 == 0) {
				boss.mCounter = 0;
				if (boss.mAi2 > 0)
					boss.mAi2 = -0.3;
				else
					boss.mAi2 = 0.3;
				boss.Target = ChooseTarget(boss.Position, { 384, 0, 0 });
			}
			if (boss.mCounter < 0)
				boss.mCounter = 0;
			if (boss.mCounter % 6 == 0) {
				for (int i = 0; i < 7; i++) {
					float radians = (glm::tau<float>() / 7.0F) * i;
					radians += boss.mAi1;
					glm::vec2 dir = { glm::cos(radians), glm::sin(radians) };

					Bullet& bullet = GetBullet();
					bullet.Position =
						glm::vec2(boss.Position) + dir * glm::sin((boss.mCounter / 200.0F) * glm::tau<float>()) * 200.0F;
					bullet.Velocity = dir * 150.0F * ((boss.mCounter + 100) / 200.0F);
					bullet.Color = 3 + i;
					if (boss.mAi2 > 0)
						bullet.Type = 1;
					bullet.Scale = 0.5F;

					bullet.Ai = BulletAI::Curve;
					bullet.Ai1 = boss.mAi2;
					bullet.Ai2 = 4;
				}

				boss.mAi1 += 0.1F;
			}
			break;
		case AiStage::TwistedLotus:
			tint.a += (tint.a < 1 ? Cry::Time::FixedTimestep() : 0);
			
			

			if (boss.mCounter < 0) {
				boss.mAi1 = 0.6;
				break;
			}
			
			if (boss.mCounter % 60 == 0 && boss.mCounter < 240) {
				boss.Target = ChooseTarget(boss.Position, {384,0,0});
				
				for (int i = 0; i < 64; i++) {
					float radians = (glm::tau<float>()/8.0f)*i;
					radians += glm::floor((i/8.0f)+1)*0.3f;
					glm::vec2 dir = {glm::cos(radians), glm::sin(radians)};

					Bullet& bullet = GetBullet();
					bullet.Position = glm::vec2(boss.Position) + HAND;
					bullet.Velocity = dir * 10.0f * glm::floor((i/8.0f)+1.0f);
					bullet.Color = 4+(boss.mCounter/60)*5;
					bullet.Scale = 0.5f;
					bullet.Type = 2;
					
				}
			}

			if (boss.mCounter > 280 & boss.mCounter < 340) {
				for (auto entity : bView) {
					Bullet& bullet = bView.get<Bullet>(entity);
					if (!bullet.Enabled)
						continue;
					bullet.Velocity += glm::normalize(bullet.Velocity) * 200.0f * Cry::Time::FixedTimestep();
					bullet.Ai = BulletAI::Curve;
					bullet.Ai1 = boss.mAi1;
					bullet.Ai2 = 2;
				}
			}

			if (boss.mCounter > 380) {
				if (boss.mAi1 > 0)
					boss.mAi1 = -0.6;
				else
					boss.mAi1 = 0.6;
	
				boss.mCounter = -1;
			}

			break;
		default:
			break;
		}
		spellBackground.SetTint(tint);
	}
}
