#pragma once

#include "entities/ISystem.hpp"
#include "glm/ext/vector_float2.hpp"
#include "glm/ext/vector_float3.hpp"
enum class BulletAI {
	Straight,
	Curve,
};
struct Bullet {
private:
	friend class BulletSystem;
	glm::vec2 mPrevPosition{};
	float mPrevRotation{};
public:
	BulletAI Ai{BulletAI::Straight};
	glm::vec2 Position{};
	glm::vec2 Velocity{};
	float Rotation{};
	float Scale{1};
	float Fade{0};
	int Depth{0};
	float Ai1{0};
	float Ai2{0};
	std::uint8_t Color{};
	std::uint8_t Type{};
	bool Enabled{false};
};

class BulletSystem : public Cry::ISystem {
public:
	BulletSystem();
	virtual void Update() override;
	virtual void FixedUpdate() override;
};
