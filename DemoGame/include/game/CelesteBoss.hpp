#pragma once
#include "entt/entity/entity.hpp"
#include "glm/ext/vector_float3.hpp"
#include <entities/ISystem.hpp>
enum class AiStage {
	NonSpell1,
	SpellCard1,
	BossEnd,
};
struct Celeste {
public:
	glm::vec3 Position{};
private:
	friend class CelesteSystem;
	AiStage mAi{AiStage::NonSpell1};
	int mCounter{0};
	int mHealth{100};
	entt::entity mSpellSign{entt::null};
	entt::entity mBattleSign{entt::null};
	entt::entity mSpellBackground{entt::null};
	glm::vec3 mPrevPosition{};
	bool mPlayerDiedThisCard{false};
};

class CelesteSystem : public Cry::ISystem {
public:
	CelesteSystem();
	virtual void Update() override;
	virtual void FixedUpdate() override;
private:

};
