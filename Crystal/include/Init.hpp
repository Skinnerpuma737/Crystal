#pragma once

namespace Cry {
	class EntityHandler;
	class Content;
	class GraphicsContext;
	class Updater;

	class Init {
	public:
		static void PreApplication();
		static void Release();

	private:
		static EntityHandler*   sEntityHandler;
		static Content*         sContentHandler;
		static GraphicsContext* sGraphicsContext;
		static Updater*         sUpdater;
	};
} // namespace Cry
