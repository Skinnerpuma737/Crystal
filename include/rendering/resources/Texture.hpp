#pragma once
#include "generic/RefCounter.hpp"
#include "generic/Resource.hpp"
#include "io/Stream.hpp"

#include <SDL3/SDL_gpu.h>
#include <string>

namespace Cry {
	class GraphicsContext;

	class Texture {
	public:
		Texture(
			Stream&            image,
			const std::string& name = "texture");

		const int& GetWidth() const;
		const int& GetHeight() const;

		virtual ~Texture();

		Resource<SDL_GPUTexture> GetTexturePtr();

	private:
		int                         mWidth              = 0;
		int                         mHeight             = 0;
		Resource<SDL_GPUTexture>    mGpuTexturePtr      = nullptr;

		RefCounted<GraphicsContext> mGraphicsContextPtr = nullptr;
		RefCounted<SDL_GPUDevice>   mGpuDevicePtr       = nullptr;
	};
} // namespace Cry
