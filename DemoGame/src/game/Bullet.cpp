#include "game/Bullet.hpp"

#include "Content.hpp"
#include "Timing.hpp"
#include "entities/Entity.hpp"
#include "entities/EntityHandler.hpp"
#include "entities/ISystem.hpp"
#include "entities/components/Transform.hpp"
#include "glm/gtc/constants.hpp"
#include "glm/trigonometric.hpp"
#include "rendering/Sprite.hpp"
#include "rendering/resources/Texture.hpp"
#include <iostream>

BulletSystem::BulletSystem() : Cry::ISystem(3) {
	constexpr int BULLET_COUNT = 5000;
	for (int i = 0; i < BULLET_COUNT; i++) {
		Cry::Entity bullet;
		bullet.AddComponent<Cry::Transform>();
		bullet.AddComponent<Cry::Sprite>()
			.SetTexture(Cry::Content::Load<Cry::Texture>("./content:/bullets.png"))
			.SetDimensions({ 72, 72 })
 		.SetSrcRect({ 0, 0, 72, 72 })
			.SetDepth(100 + i);
		bullet.AddComponent<Bullet>();
	}
}

void BulletSystem::Update() {
	auto bView = Cry::EntityHandler::GetView<Bullet, Cry::Transform, Cry::Sprite>();
	for (auto entity : bView) {
		auto [bullet, transform, sprite] = bView.get<Bullet, Cry::Transform, Cry::Sprite>(entity);
		transform.SetPosition(glm::mix(glm::vec3(bullet.mPrevPosition, 0.0f), glm::vec3(bullet.Position, 0.0f),
									   Cry::Time::InterpolationFactor()));

		//float rotation = glm::mix(bullet.mPrevRotation, bullet.Rotation, 1.0f);
		float delta = glm::mod((bullet.Rotation-bullet.mPrevRotation)+glm::pi<float>(),glm::tau<float>()) - glm::pi<float>();
		transform.SetRotation({ 0, 0, bullet.mPrevRotation + delta*Cry::Time::InterpolationFactor() });

		bullet.Fade += (0 - bullet.Fade) * 8 * Cry::Time::DeltaTime();
		if (!bullet.Enabled) {
			transform.SetScale({ 0, 0, 0 });
		} else {
			float scale = bullet.Scale * (1 + bullet.Fade);
			float alpha = (1 - bullet.Fade);
			transform.SetScale({ scale,scale,scale });
			sprite.SetTint({1,1,1,alpha});
			sprite.SetSrcRect({bullet.Color*72, bullet.Type*72,72,72});
		}
	}
}

void BulletSystem::FixedUpdate() {
	auto bView = Cry::EntityHandler::GetView<Bullet>();
	for (auto entity : bView) {
		Bullet& bullet = bView.get<Bullet>(entity);
		if (!bullet.Enabled) {
			continue;
		}
		bullet.mPrevPosition = bullet.Position;
		bullet.mPrevRotation = bullet.Rotation;

		if (bullet.Position.x < -256 || bullet.Position.y < -256 || bullet.Position.y > 1000 || bullet.Position.x > 1000) {
			bullet.Enabled = false;
			continue;
		}
		switch (bullet.Ai) {
		case BulletAI::Straight:
			bullet.Position += bullet.Velocity * Cry::Time::FixedTimestep();
			bullet.Rotation = glm::atan(bullet.Velocity.y, bullet.Velocity.x) - glm::half_pi<float>();
			break;
		case BulletAI::Curve:
			float mag = glm::length(bullet.Velocity);
			bullet.Velocity = glm::normalize(bullet.Velocity);
			float angle = glm::atan(bullet.Velocity.y,bullet.Velocity.x);
			angle += bullet.Ai1 * Cry::Time::FixedTimestep();

			bullet.Velocity = glm::vec2(glm::cos(angle),glm::sin(angle)) * mag;
			
			bullet.Position += bullet.Velocity * Cry::Time::FixedTimestep();
			bullet.Rotation = angle - glm::half_pi<float>();
			

			bullet.Ai2 -= Cry::Time::FixedTimestep();
			if (bullet.Ai2 < 0)
				bullet.Ai = BulletAI::Straight;
			break;

		}
	}
}
