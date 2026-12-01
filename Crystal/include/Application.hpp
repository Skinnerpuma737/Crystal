#pragma once

namespace Cry {
	/**
	 * @brief
	 * Base class for any Application,
	 * Applications inherit from this class and overload the functions
	 */
	class Application {
	public:
		Application();
		virtual ~Application() = default;

		/**
		 * @brief
		 * Starts the execution of the Application
		 */
		void         Run();

		/**
		 * @brief
		 * Called on the first frame of execution
		 */
		virtual void Start() {}

		/**
		 * @brief
		 * Called every frame of execution
		 */
		virtual void Update() {}

		/**
		 * @brief
		 * Called on a fixed timestep interval
		 * @details
		 * This function is intended for deterministic events such as physics
		 */
		virtual void FixedUpdate() {}

		/**
		 * @brief
		 * Called after Update and FixedUpdate
		 * @details
		 * This function is intended for rendering
		 */
		virtual void Render() {}

		/**
		 * @brief
		 * Called as the application is exiting
		 * @details
		 * This function is intended for releasing resources
		 */
		virtual void Exit() {};
	};
} // namespace Cry
