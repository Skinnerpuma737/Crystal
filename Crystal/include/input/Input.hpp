#pragma once
#include "SDL3/SDL_scancode.h"
#include <functional>
#include <typeindex>
#include <vector>
#define SC(X) SDL_SCANCODE_##X
namespace Cry {
	enum class Keys {
		Unknown = SC(UNKNOWN),
		A = SC(A),
		B = SC(B),
		C = SC(B),
		D = SC(D),
		E = SC(E),
		F = SC(F),
		G = SC(G),
		H = SC(H),
		I = SC(I),
		J = SC(J),
		K = SC(K),
		L = SC(L),
		M = SC(M),
		N = SC(N),
		O = SC(O),
		P = SC(P),
		Q = SC(Q),
		R = SC(R),
		S = SC(S),
		T = SC(T),
		U = SC(U),
		V = SC(V),
		W = SC(W),
		X = SC(X),
		Y = SC(Y),
		Z = SC(Z),

		Alpha1 = SC(1),
		Alpha2 = SC(2),
		Alpha3 = SC(3),
		Alpha4 = SC(4),
		Alpha5 = SC(5),
		Alpha6 = SC(6),
		Alpha7 = SC(7),
		Alpha8 = SC(8),
		Alpha9 = SC(9),
		Alpha0 = SC(0),

		Return = SC(RETURN),
		Escape = SC(ESCAPE),
		Backspace = SC(BACKSPACE),
		Tab = SC(TAB),
		Space = SC(SPACE),

		Subtract = SC(MINUS),
		Equals = SC(EQUALS),
		OpenBracket = SC(LEFTBRACKET),
		CloseBracket = SC(RIGHTBRACKET),
		BackSlash = SC(BACKSLASH),

		SemiColon = SC(SEMICOLON),
		Apostrophe = SC(APOSTROPHE),
		Grave = SC(GRAVE),
		Comma = SC(COMMA),
		Period = SC(PERIOD),
		Slash = SC(SLASH),

		CapsLock = SC(CAPSLOCK),

		F1 = SC(F1),
		F2 = SC(F2),
		F3 = SC(F3),
		F4 = SC(F4),
		F5 = SC(F5),
		F6 = SC(F6),
		F7 = SC(F7),
		F8 = SC(F8),
		F9 = SC(F9),
		F10 = SC(F10),
		F11 = SC(F11),
		F12 = SC(F12),

		PrintScreen = SC(PRINTSCREEN),
		ScrollLock = SC(SCROLLLOCK),
		Pause = SC(PAUSE),
		Insert = SC(INSERT),

		Home = SC(HOME),
		PageUp = SC(PAGEUP),
		Delete = SC(DELETE),
		End = SC(END),
		PageDown = SC(PAGEDOWN),
		
		Right = SC(RIGHT),
		Left = SC(LEFT),
		Down = SC(DOWN),
		Up = SC(UP),

		NumLock = SC(NUMLOCKCLEAR),

		NumDivide = SC(KP_DIVIDE),
		NumMultiply = SC(KP_MULTIPLY),
		NumSubtract = SC(KP_MINUS),
		NumAdd = SC(KP_PLUS),
		NumEnter = SC(KP_ENTER),
		Num1 = SC(KP_1),
		Num2 = SC(KP_2),
		Num3 = SC(KP_3),
		Num4 = SC(KP_4),
		Num5 = SC(KP_5),
		Num6 = SC(KP_6),
		Num7 = SC(KP_7),
		Num8 = SC(KP_8),
		Num9 = SC(KP_9),
		Num0 = SC(KP_0),
		NumPeriod = SC(KP_PERIOD),

		IsoBackSlash = SC(NONUSBACKSLASH),

		Application = SC(APPLICATION),

		LeftControl = SC(LCTRL),
		LeftShift = SC(LSHIFT),
		LeftAlt = SC(LALT),
		LeftSuper = SC(LGUI),
		RightControl = SC(RCTRL),
		RightShift = SC(RSHIFT),
		RightAlt = SC(RALT),
		RightSuper = SC(RGUI),
	};
	class Input {
	public:
		class BindingBase {

		};
	
		class Action {
		public:
			Action(const std::type_index& actionType) : mActionType(actionType) {}	
		private:
			friend class Input;
			std::vector<std::function<void(const Action& action)>> mOnValueChangedCallbacks;
			virtual void Update() {
				//Input& ref = *a;
			};		
			std::type_index mActionType;
		};

		class TestAction : public Action {
		public:
			TestAction() : Action(std::type_index(typeid(TestAction))) {}
				
			
		};	
	private:
		void Test() {

		}

	};
}
