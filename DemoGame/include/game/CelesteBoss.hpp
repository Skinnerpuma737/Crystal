#pragma once
#include "entt/entity/entity.hpp"
#include "glm/ext/vector_float3.hpp"
#include <entities/ISystem.hpp>
enum class AiStage {
	NonSpell1,
	SpellCard1,
	NonSpell2,
	TwistedLotus,
	BossEnd,
};
enum class SpritePose {
	Standing,
	Attacking,
};
struct Celeste {
public:
	glm::vec3 Position{};
	glm::vec3 Target{};
private:
	friend class CelesteSystem;
	SpritePose mSpritePose{SpritePose::Standing};
	AiStage mAi{AiStage::NonSpell1};
	float mAnimationTimer{0};
	float mPortraitTimer{1.0};
	int mCounter{0};
	int mHealth{100};

	float mAi1;
	float mAi2;


	entt::entity mSpellSign{entt::null};
	entt::entity mBattleSign{entt::null};
	entt::entity mSpellBackground{entt::null};
	entt::entity mPortrait{entt::null};
	glm::vec3 mPrevPosition{};
	bool mPlayerDiedThisCard{false};
};

class CelesteSystem : public Cry::ISystem {
public:
	CelesteSystem();
	virtual void Update() override;
	virtual void FixedUpdate() override;
	int SpriteOrder{0};
private:
};
