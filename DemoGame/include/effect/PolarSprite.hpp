#pragma once
#include "entities/Entity.hpp"
#include "entities/EntityHandler.hpp"
#include "rendering/RenderPass.hpp"
#include "rendering/resources/Buffer.hpp"

#include <entities/ISystem.hpp>
#include <rendering/Renderer2D.hpp>

struct PolarSprite {
	float Width{ 1 };
	float Sector{ 1 };
	std::uint32_t Instances{ 1 };
};

struct SpellSign {
private:
	friend class SpellSignSystem;
	float mTime{ 0 };
	glm::vec3 mSavedPosition{ 0, 0, 0 };
	bool mPrevCapture{ false };

public:
	bool Hide{ true };
	bool Capture{ false };
	glm::vec3 Target{ 0, 0, 0 };
	float Smoothing{ 1.0 };
};

struct BattleSign {
private:
	friend class SpellSignSystem;
	float mTime{ 0 };

public:
	glm::vec3 Target;
	float Smoothing{ 1.0 };
	bool Capture{ false };
	bool Hide{ false };
};

class PolarShaderLayer : public Cry::Renderer2D::IRenderLayer {
public:
	PolarShaderLayer();

protected:
	virtual void CreateRenderData(
		const std::vector<Cry::Entity>& sprites) override;
	virtual void UpdateRenderData(
		const std::vector<Cry::Entity>& sprites) override;
	virtual void BindRenderData(
		Cry::RenderPass& renderPass) override;

private:
	struct Data {
		float Width;
		float Sector;
		std::uint32_t Instances;
		float Padding;
	};

	std::vector<Data> mData{};
	Cry::Buffer mDataBuffer{ sizeof(Data) * 128, Cry::BufferType::Uniform };
};

class SpellSignSystem : public Cry::ISystem {
public:
	SpellSignSystem();
	virtual void Update() override;
	virtual void FixedUpdate() override;
};
