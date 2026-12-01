#include "effect/Scrolling.hpp"

#include "Timing.hpp"
#include "entities/EntityHandler.hpp"
#include "entities/ISystem.hpp"
#include "entities/components/Transform.hpp"

ScrollingSystem::ScrollingSystem() : Cry::ISystem(-20) {}

void ScrollingSystem::Update() {
	auto view = Cry::EntityHandler::GetView<Scrolling, Cry::Transform>();
	for (auto entity : view) {
		auto [scrolling, transform] = view.get<Scrolling, Cry::Transform>(entity);
		transform.SetPosition(transform.GetPosition() +
							  glm::vec3(scrolling.Velocity.x, scrolling.Velocity.y, 0) * Cry::Time::DeltaTime());
		if (transform.GetPosition().x > scrolling.Loop.x) {
			transform.SetPosition(transform.GetPosition() - glm::vec3(scrolling.Loop.x, 0, 0));
		} else if (transform.GetPosition().x < 0) {
			transform.SetPosition(transform.GetPosition() + glm::vec3(scrolling.Loop.x, 0, 0));
		}
		if (transform.GetPosition().y > scrolling.Loop.y) {
			transform.SetPosition(transform.GetPosition() - glm::vec3(0, scrolling.Loop.y, 0));
		} else if (transform.GetPosition().y < 0) {
			transform.SetPosition(transform.GetPosition() + glm::vec3(0, scrolling.Loop.y, 0));
		}
	}
}

void ScrollingSystem::FixedUpdate() {}
