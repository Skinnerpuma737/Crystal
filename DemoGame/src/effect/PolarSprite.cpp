#include "effect/PolarSprite.hpp"

#include "entities/EntityHandler.hpp"
#include "entities/ISystem.hpp"
#include "entities/components/Transform.hpp"
#include "rendering/resources/Shader.hpp"

#include <Timing.hpp>

PolarShaderLayer::PolarShaderLayer() :
	Cry::Renderer2D::IRenderLayer(Cry::Content::Load<Cry::Shader>("./shaders:/Circle.fs"),
								  Cry::Content::Load<Cry::Shader>("./core:/CoreSprite.vs")) {}

void PolarShaderLayer::CreateRenderData(
	const std::vector<Cry::Entity>& sprites) {
	auto view = Cry::EntityHandler::GetView<PolarSprite>();
	mData.clear();
	for (auto& sprite : sprites) {
		if (!view.contains(sprite)) {
			continue;
		}
		PolarSprite& ps = view.get<PolarSprite>(sprite);
		mData.push_back({
			.Width = ps.Width,
			.Sector = ps.Sector,
			.Instances = ps.Instances,
		});
	}
}

void PolarShaderLayer::UpdateRenderData(
	const std::vector<Cry::Entity>& sprites) {
	auto view = Cry::EntityHandler::GetView<PolarSprite>();
	std::size_t index{ 0 };
	for (auto& sprite : sprites) {
		if (!view.contains(sprite)) {
			continue;
		}
		PolarSprite& ps = view.get<PolarSprite>(sprite);
		Data& data = mData[index++];
		data.Width = ps.Width;
		data.Sector = ps.Sector;
		data.Instances = ps.Instances;
	}
	if (mData.size()) {
		mDataBuffer.CopyData(mData.data(), mData.size() * sizeof(Data), 0, true);
	}
}

void PolarShaderLayer::BindRenderData(
	Cry::RenderPass& renderPass) {
	renderPass.BindUniformBuffer(Cry::ShaderType::Fragment, mDataBuffer, 0);
}

SpellSignSystem::SpellSignSystem() : Cry::ISystem(-10) {}

void SpellSignSystem::Update() {
	auto view1 = Cry::EntityHandler::GetView<PolarSprite, SpellSign, Cry::Transform>();
	auto view2 = Cry::EntityHandler::GetView<PolarSprite, BattleSign, Cry::Transform>();
	auto easing = [](const float& t) {
		return t == 0 ? 0 : t == 1 ? 1 : t < 0.5 ? std::pow(2, 20 * t - 10) / 2 : (2 - std::pow(2, -20 * t + 10)) / 2;
	};

	auto cubicOut = [](const float& t) {
		return 1 - glm::pow(1.0F - t, 3);
	};
	for (auto entity : view1) {
		auto [polar, spell, transform] = view1.get<PolarSprite, SpellSign, Cry::Transform>(entity);
		if (spell.Hide) {
			transform.SetScale({ 0, 0, 0 });
			transform.SetPosition(spell.Target);
			spell.mTime = 0;
			spell.Capture = false;
			continue;
		}

		if (spell.mPrevCapture != spell.Capture) {
			spell.mTime = 0;
		}

		spell.mTime += Cry::Time::DeltaTime();
		transform.SetRotation(transform.GetRotation() + glm::vec3(0, 0, Cry::Time::DeltaTime() * 4.0F));
		if (!spell.Capture) {
			transform.SetPosition(
				glm::mix(transform.GetPosition(), spell.Target, spell.Smoothing * Cry::Time::DeltaTime()));
			transform.SetScale(glm::mix((spell.mTime * 8 > 1 ? 1 : spell.mTime * 8) * glm::vec3(0.7F, 0.7F, 0.7F),
										glm::vec3(1.0F, 1.0F, 1.0), easing(spell.mTime)));
			polar.Width = glm::mix(1.0F, 8.0F, easing(spell.mTime));
			spell.mPrevCapture = spell.Capture;
			spell.mSavedPosition = transform.GetPosition();
			continue;
		}

		transform.SetPosition(
			glm::mix(spell.mSavedPosition, spell.Target, cubicOut(spell.mTime > 1 ? 1 : spell.mTime)));
		if (spell.mTime < 1) {
			transform.SetScale(glm::mix(glm::vec3(1.0F, 1.0F, 1.0F), glm::vec3(0.5F, 0.5F, 0.5F), easing(spell.mTime)));
		} else {
			float scale = transform.GetScale().x;
			scale -= (scale > 0 ? 1.0F : 0) * Cry::Time::DeltaTime();
			transform.SetScale(glm::vec3(1.0F, 1.0F, 1.0F) * scale);
			spell.Hide = scale < 0;
		}

		polar.Width = glm::mix(8.0F, 1.0F, easing(spell.mTime));
		spell.mPrevCapture = spell.Capture;
	}

	for (auto entity : view2) {
		auto [polar, battle, transform] = view2.get<PolarSprite, BattleSign, Cry::Transform>(entity);
		if (battle.Hide) {
			battle.mTime = 0;
			transform.SetScale({ 0, 0, 0 });
			transform.SetPosition(battle.Target);
			battle.Capture = false;
			continue;
		}

		battle.mTime += Cry::Time::DeltaTime();
		transform.SetRotation(transform.GetRotation() - glm::vec3(0, 0, Cry::Time::DeltaTime() * 4.0F));
		if (!battle.Capture) {
			transform.SetPosition(
				glm::mix(transform.GetPosition(), battle.Target, battle.Smoothing * Cry::Time::DeltaTime()));
			transform.SetScale(glm::mix(glm::vec3(50.0F, 50.0F, 50.0F), glm::vec3(1.1f,1.1f,1.1f), easing(battle.mTime)));
			polar.Width = glm::mix(50.0f,8.0f,easing(battle.mTime));
			continue;
		}
		float scale = transform.GetScale().x;
		scale += 10 * Cry::Time::DeltaTime();
		if (scale > 7) {
			scale = 100;
			battle.Hide = true;
		}
		battle.mTime = 0;
		transform.SetScale(glm::vec3(1.0f,1.0f,1.0f) * scale);
	}
}

void SpellSignSystem::FixedUpdate() {}
