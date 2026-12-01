#pragma once
#include <Application.hpp>
#include <rendering/Renderer2D.hpp>
class Main : public Cry::Application {
public:
	Main();
	virtual void Start() override;
	virtual void Update() override;
	virtual void FixedUpdate() override;
	virtual void Render() override;
	virtual void Exit() override;
private:
	Cry::Renderer2D mRenderer{768,896};
};
