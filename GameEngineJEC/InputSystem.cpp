// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// 
// Add Mapping By Tomohiro Nozue
// ----------------------------------------------------------------

#include "InputSystem.h"
#include <SDL/SDL.h>
#include <cstring>
#include <map>
#include <vector>

bool KeyboardState::GetKeyValue(SDL_Scancode keyCode) const
{
	return mCurrState[keyCode] == 1;
}

ButtonState KeyboardState::GetKeyState(SDL_Scancode keyCode) const
{
	if (mPrevState[keyCode] == 0)
	{
		if (mCurrState[keyCode] == 0)
		{
			return ENone;
		}
		else
		{
			return EPressed;
		}
	}
	else // Prev state must be 1
	{
		if (mCurrState[keyCode] == 0)
		{
			return EReleased;
		}
		else
		{
			return EHeld;
		}
	}
}

bool MouseState::GetButtonValue(int button) const
{
	return (SDL_BUTTON(button) & mCurrButtons) == 1;
}

ButtonState MouseState::GetButtonState(int button) const
{
	int mask = SDL_BUTTON(button);
	if ((mask & mPrevButtons) == 0)
	{
		if ((mask & mCurrButtons) == 0)
		{
			return ENone;
		}
		else
		{
			return EPressed;
		}
	}
	else
	{
		if ((mask & mCurrButtons) == 0)
		{
			return EReleased;
		}
		else
		{
			return EHeld;
		}
	}
}

bool ControllerState::GetButtonValue(SDL_GameControllerButton button) const
{
	return mCurrButtons[button] == 1;
}

ButtonState ControllerState::GetButtonState(SDL_GameControllerButton button) const
{
	if (mPrevButtons[button] == 0)
	{
		if (mCurrButtons[button] == 0)
		{
			return ENone;
		}
		else
		{
			return EPressed;
		}
	}
	else // Prev state must be 1
	{
		if (mCurrButtons[button] == 0)
		{
			return EReleased;
		}
		else
		{
			return EHeld;
		}
	}
}

float ControllerState::GetStick(SDL_GameControllerAxis code)
{
	float ret = 0;
	switch (code) {
	case SDL_CONTROLLER_AXIS_LEFTX:
		ret = GetLeftStick().x;
		break;

	case SDL_CONTROLLER_AXIS_LEFTY:
		ret = GetLeftStick().y;
		break;

	case SDL_CONTROLLER_AXIS_RIGHTX:
		ret = GetRightStick().x;
		break;

	case SDL_CONTROLLER_AXIS_RIGHTY:
		ret = GetRightStick().y;
		break;

	case SDL_CONTROLLER_AXIS_TRIGGERLEFT:
		ret = GetLeftTrigger();
		break;

	case SDL_CONTROLLER_AXIS_TRIGGERRIGHT:
		ret = GetRightTrigger();
		break;
	}
	return ret;
}



bool InputSystem::Initialize()
{
	// Keyboard
	// Assign current state pointer
	mState.Keyboard.mCurrState = SDL_GetKeyboardState(NULL);
	// Clear previous state memory
	memset(mState.Keyboard.mPrevState, 0,
		SDL_NUM_SCANCODES);

	// Mouse (just set everything to 0)
	mState.Mouse.mCurrButtons = 0;
	mState.Mouse.mPrevButtons = 0;

	// Get the connected controller, if it exists
	mController = SDL_GameControllerOpen(0);
	// Initialize controller state
	mState.Controller.mIsConnected = (mController != nullptr);
	memset(mState.Controller.mCurrButtons, 0,
		SDL_CONTROLLER_BUTTON_MAX);
	memset(mState.Controller.mPrevButtons, 0,
		SDL_CONTROLLER_BUTTON_MAX);

	return true;
}

void InputSystem::Shutdown()
{
}

void InputSystem::PrepareForUpdate()
{
	// Copy current state to previous
	// Keyboard
	memcpy(mState.Keyboard.mPrevState,
		mState.Keyboard.mCurrState,
		SDL_NUM_SCANCODES);

	// Mouse
	mState.Mouse.mPrevButtons = mState.Mouse.mCurrButtons;
	mState.Mouse.mIsRelative = false;
	mState.Mouse.mScrollWheel = Vector2::Zero;

	// Controller
	memcpy(mState.Controller.mPrevButtons,
		mState.Controller.mCurrButtons,
		SDL_CONTROLLER_BUTTON_MAX);
}

void InputSystem::Update()
{
	// Mouse
	int x = 0, y = 0;
	if (mState.Mouse.mIsRelative)
	{
		mState.Mouse.mCurrButtons =
			SDL_GetRelativeMouseState(&x, &y);
	}
	else
	{
		mState.Mouse.mCurrButtons =
			SDL_GetMouseState(&x, &y);
	}

	mState.Mouse.mMousePos.x = static_cast<float>(x);
	mState.Mouse.mMousePos.y = static_cast<float>(y);

	// Controller
	// Buttons
	for (int i = 0; i < SDL_CONTROLLER_BUTTON_MAX; i++)
	{
		mState.Controller.mCurrButtons[i] =
			SDL_GameControllerGetButton(mController,
				SDL_GameControllerButton(i));
	}

	// Triggers
	mState.Controller.mLeftTrigger =
		Filter1D(SDL_GameControllerGetAxis(mController,
			SDL_CONTROLLER_AXIS_TRIGGERLEFT));
	mState.Controller.mRightTrigger =
		Filter1D(SDL_GameControllerGetAxis(mController,
			SDL_CONTROLLER_AXIS_TRIGGERRIGHT));

	// Sticks
	x = SDL_GameControllerGetAxis(mController,
		SDL_CONTROLLER_AXIS_LEFTX);
	y = -SDL_GameControllerGetAxis(mController,
		SDL_CONTROLLER_AXIS_LEFTY);
	mState.Controller.mLeftStick = Filter2D(x, y);

	x = SDL_GameControllerGetAxis(mController,
		SDL_CONTROLLER_AXIS_RIGHTX);
	y = -SDL_GameControllerGetAxis(mController,
		SDL_CONTROLLER_AXIS_RIGHTY);
	mState.Controller.mRightStick = Filter2D(x, y);
}

void InputSystem::ProcessEvent(SDL_Event& event)
{
	switch (event.type)
	{
	case SDL_MOUSEWHEEL:
		mState.Mouse.mScrollWheel = Vector2(
			static_cast<float>(event.wheel.x),
			static_cast<float>(event.wheel.y));
		break;
	default:
		break;
	}
}

void InputSystem::SetRelativeMouseMode(bool value)
{
	SDL_bool set = value ? SDL_TRUE : SDL_FALSE;
	SDL_SetRelativeMouseMode(set);

	mState.Mouse.mIsRelative = value;
}

float InputSystem::Filter1D(int input)
{
	// A value < dead zone is interpreted as 0%
	const int deadZone = 250;
	// A value > max value is interpreted as 100%
	const int maxValue = 30000;

	float retVal = 0.0f;

	// Take absolute value of input
	int absValue = input > 0 ? input : -input;
	// Ignore input within dead zone
	if (absValue > deadZone)
	{
		// Compute fractional value between dead zone and max value
		retVal = static_cast<float>(absValue - deadZone) /
			(maxValue - deadZone);
		// Make sure sign matches original value
		retVal = input > 0 ? retVal : -1.0f * retVal;
		// Clamp between -1.0f and 1.0f
		retVal = Math::Clamp(retVal, -1.0f, 1.0f);
	}

	return retVal;
}

Vector2 InputSystem::Filter2D(int inputX, int inputY)
{
	const float deadZone = 8000.0f;
	const float maxValue = 30000.0f;

	// Make into 2D vector
	Vector2 dir;
	dir.x = static_cast<float>(inputX);
	dir.y = static_cast<float>(inputY);

	float length = dir.Length();

	// If length < deadZone, should be no input
	if (length < deadZone)
	{
		dir = Vector2::Zero;
	}
	else
	{
		// Calculate fractional value between
		// dead zone and max value circles
		float f = (length - deadZone) / (maxValue - deadZone);
		// Clamp f between 0.0f and 1.0f
		f = Math::Clamp(f, 0.0f, 1.0f);
		// Normalize the vector, and then scale it to the
		// fractional value
		dir *= f / length;
	}

	return dir;
}


enum _InputType
{
	EKeyboard,
	EMouse,
	EController0
};

enum _MouseButton
{
	E_None = 0,
	E_Left,
	E_Middle,
	E_Right
};

struct _InputActionMap
{
	_InputType inputType;
	int code;
};

struct _InputAxisMap
{
	_InputType inputType;
	int code;
	float value;
};

//ActionMappings
static std::map<std::string, std::vector<_InputActionMap>> actionMappings =
{
	{
		"Jump",
		{
			{EKeyboard,SDL_SCANCODE_SPACE},
			{EMouse,_MouseButton::E_Left},
			{EController0,SDL_CONTROLLER_BUTTON_Y}
		}
	},
	{
		"Fire",
		{
			{ EKeyboard,SDL_SCANCODE_C},
			{ EMouse,_MouseButton::E_Right},
			{ EController0,SDL_CONTROLLER_BUTTON_B },
		}
	},
	{
		"SceneNext",
		{
			{ EKeyboard,SDL_SCANCODE_F1},
			{ EController0,SDL_CONTROLLER_BUTTON_START },			
		}
	}
};

//AxisMappings
static std::map<std::string, std::vector<_InputAxisMap>> axisMappings =
{
	{
		"MoveForward",
		{
			{EKeyboard,SDL_SCANCODE_W,1.f},
			{EKeyboard,SDL_SCANCODE_S,-1.f},

			{EController0,SDL_CONTROLLER_AXIS_LEFTY,1.f},
		}
	},
	{
		"MoveRight",
		{
			{EKeyboard,SDL_SCANCODE_D,1.f},
			{EKeyboard,SDL_SCANCODE_A,-1.f},
#if 1
			{EController0,SDL_CONTROLLER_AXIS_LEFTX,1.f},
#else
			{EController0,SDL_CONTROLLER_AXIS_TRIGGERRIGHT,1.f},
			{EController0,SDL_CONTROLLER_AXIS_TRIGGERLEFT,-1.f},
#endif
		}
	}
};

ButtonState InputSystem::GetActionMapingState(const std::string& actionName)
{
	ButtonState state = ENone;
	if (actionMappings.find(actionName) != actionMappings.end()) {
		auto mapping = actionMappings[actionName];
		for (auto itr = mapping.begin(); itr != mapping.end(); ++itr) {

			switch ((*itr).inputType) {
			case EKeyboard:
				state = mState.Keyboard.GetKeyState((SDL_Scancode)(*itr).code);
				break;

			case EMouse:
				state = mState.Mouse.GetButtonState((*itr).code);
				break;

			case EController0:
				state = mState.Controller.GetButtonState((SDL_GameControllerButton)(*itr).code);
				break;

			}

			if (state != ENone) break;
		}
	}
	return state;
}

float InputSystem::GetAxisMapingValue(const std::string& actionName)
{
	ButtonState state = ENone;
	float ret = 0.f;
	if (axisMappings.find(actionName) != axisMappings.end()) {
		auto mapping = axisMappings[actionName];
		for (auto itr = mapping.begin(); itr != mapping.end(); ++itr) {

			switch ((*itr).inputType) {
			case EKeyboard:
				state = mState.Keyboard.GetKeyState((SDL_Scancode)(*itr).code);
				break;

			case EMouse:
				state = mState.Mouse.GetButtonState((*itr).code);
				break;

			case EController0:
				if( ret <= 0.001f)
					ret = mState.Controller.GetStick((SDL_GameControllerAxis)(*itr).code) * (*itr).value;
				break;
			}

			if (state != ENone) {
				ret = (*itr).value;
				break;
			}
		}
	}
	return ret;
}
