#pragma once

#include "SDL3_ttf/SDL_ttf.h"
#include "generic/RefCounter.hpp"
#include <cstdint>
namespace Cry {	
	enum class FontAlignment {
		Left = TTF_HORIZONTAL_ALIGN_LEFT,
		Centre = TTF_HORIZONTAL_ALIGN_CENTER,
		Right = TTF_HORIZONTAL_ALIGN_RIGHT,
	};

	enum class FontStyle : std::uint32_t {
		Normal = TTF_STYLE_NORMAL,
		Bold = TTF_STYLE_BOLD,
		Italic = TTF_STYLE_ITALIC,
		Underline = TTF_STYLE_UNDERLINE,
		StrikeThrough = TTF_STYLE_STRIKETHROUGH,
	};

	inline FontStyle operator |(FontStyle lhs, FontStyle rhs) {
		return static_cast<FontStyle>(static_cast<std::uint32_t>(lhs) | static_cast<std::uint32_t>(rhs));
	}
	class Font {
	public:
		void SetAlignment(const FontAlignment& alignment);
		

		void SetFontSize(const float& size);
		void SetFontStyle(const FontStyle& style);

		float GetFontSize() const;
		FontStyle GetFontStyle() const;

	private:
		RefCounted<TTF_Font> mFontPtr;
	};
}
