#pragma once
#include "entities/ISystem.hpp"
#include "glm/ext/vector_float2.hpp"
struct Scrolling {
	glm::vec2 Velocity;
	glm::vec2 Loop;
};

class ScrollingSystem : public Cry::ISystem {
public:
	ScrollingSystem();
	virtual void Update() override;
	virtual void FixedUpdate() override;

};
