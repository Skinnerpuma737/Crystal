#include "input/Input.hpp"

#include "SDL3/SDL_keyboard.h"
#include "SDL3/SDL_stdinc.h"

#include <cinttypes>
using namespace Cry;

void Input::Update() {
	int count;
	const bool* state = SDL_GetKeyboardState(&count);
	if (mKeyState) {
		SDL_memcpy(&mPreviousStates, mKeyState, sKeyStateCount);
	}
	mKeyState = state;
	sKeyStateCount = count;
}

bool Input::IsKeyDown(
	const Keys& key) {
	return mKeyState[static_cast<std::uint32_t>(key)];
}

bool Input::IsKeyPressed(
	const Keys& key) {
	return !mPreviousStates[static_cast<std::uint32_t>(key)] && mKeyState[static_cast<std::uint32_t>(key)];
}

bool Input::IsKeyReleased(
	const Keys& key) {
	return mPreviousStates[static_cast<std::uint32_t>(key)] && !mKeyState[static_cast<std::uint32_t>(key)];
}
