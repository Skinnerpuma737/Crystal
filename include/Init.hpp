#pragma once

namespace Cry {
	class EntityHandler;
	class Content;
	class GraphicsContext;

	class Init {
	public:
		static void PreApplication();
		static void Release();

	private:
		static EntityHandler*   sEntityHandler;
		static Content*         sContentHandler;
		static GraphicsContext* sGraphicsContext;
	};
} // namespace Cry
