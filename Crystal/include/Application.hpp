#pragma once
namespace Cry {
	class Application {
	public:
		Application();
		virtual ~Application() = default;

		void Run();

		virtual void Start() {}
		virtual void Update() {}
		virtual void FixedUpdate() {}
		virtual void Render() {}
		virtual void Exit() {};
	};
}