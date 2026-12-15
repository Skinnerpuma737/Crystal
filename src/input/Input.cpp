#include "input/Input.hpp"

#include "SDL3/SDL_keyboard.h"
#include "SDL3/SDL_stdinc.h"

#include <cinttypes>
#include <iostream>
using namespace Cry;

void Input::Update() {
	int count;
	
	SDL_memcpy(mPreviousStates, mKeyState, sKeyStateCount);
	const bool* state = SDL_GetKeyboardState(&count);
	
	SDL_memcpy(mKeyState, state, count);
	sKeyStateCount = count;
}

bool Input::IsKeyDown(
	const Keys& key) {
	return mKeyState[static_cast<std::uint32_t>(key)];
}

bool Input::IsKeyPressed(
	const Keys& key) {
//	std::cout << mPreviousStates[static_cast<std::uint32_t>(key)] << "," << mKeyState[static_cast<std::uint32_t>(key)] << "\n";
	return !mPreviousStates[static_cast<std::uint32_t>(key)] && mKeyState[static_cast<std::uint32_t>(key)];
}

bool Input::IsKeyReleased(
	const Keys& key) {
	return mPreviousStates[static_cast<std::uint32_t>(key)] && !mKeyState[static_cast<std::uint32_t>(key)];
}
