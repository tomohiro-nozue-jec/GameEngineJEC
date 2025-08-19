// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// Add Mapping By Tomohiro Nozue
// ----------------------------------------------------------------

#include "InputSystem.h"
#include <SDL/SDL.h>
#include <cstring>
#include <map>
#include <vector>

// ========================= KeyboardState =========================

/**
 * @brief 現在のキーが押されているかを取得
 * @param keyCode SDLスキャンコード
 * @return 押されていればtrue
 */
bool KeyboardState::GetKeyValue(SDL_Scancode keyCode) const
{
    return mCurrState[keyCode] == 1;
}

/**
 * @brief キーの状態を取得
 * @param keyCode SDLスキャンコード
 * @return ButtonState
 */
ButtonState KeyboardState::GetKeyState(SDL_Scancode keyCode) const
{
    if (mPrevState[keyCode] == 0)
    {
        return mCurrState[keyCode] == 0 ? ENone : EPressed;
    }
    else
    {
        return mCurrState[keyCode] == 0 ? EReleased : EHeld;
    }
}

// ========================= MouseState =========================

/**
 * @brief 指定マウスボタンが押されているかを取得
 * @param button ボタン番号
 * @return 押されていればtrue
 */
bool MouseState::GetButtonValue(int button) const
{
    return (SDL_BUTTON(button) & mCurrButtons) == 1;
}

/**
 * @brief マウスボタンの状態を取得
 * @param button ボタン番号
 * @return ButtonState
 */
ButtonState MouseState::GetButtonState(int button) const
{
    int mask = SDL_BUTTON(button);
    if ((mask & mPrevButtons) == 0)
    {
        return (mask & mCurrButtons) == 0 ? ENone : EPressed;
    }
    else
    {
        return (mask & mCurrButtons) == 0 ? EReleased : EHeld;
    }
}

// ========================= ControllerState =========================

/**
 * @brief 指定コントローラボタンが押されているかを取得
 * @param button SDLコントローラボタン
 * @return 押されていればtrue
 */
bool ControllerState::GetButtonValue(SDL_GameControllerButton button) const
{
    return mCurrButtons[button] == 1;
}

/**
 * @brief コントローラボタンの状態を取得
 * @param button SDLコントローラボタン
 * @return ButtonState
 */
ButtonState ControllerState::GetButtonState(SDL_GameControllerButton button) const
{
    if (mPrevButtons[button] == 0)
    {
        return mCurrButtons[button] == 0 ? ENone : EPressed;
    }
    else
    {
        return mCurrButtons[button] == 0 ? EReleased : EHeld;
    }
}

/**
 * @brief 指定スティック・トリガーの値を取得
 * @param code SDLコントローラ軸
 * @return 軸の値
 */
float ControllerState::GetStick(SDL_GameControllerAxis code)
{
    switch (code) {
    case SDL_CONTROLLER_AXIS_LEFTX:   return GetLeftStick().x;
    case SDL_CONTROLLER_AXIS_LEFTY:   return GetLeftStick().y;
    case SDL_CONTROLLER_AXIS_RIGHTX:  return GetRightStick().x;
    case SDL_CONTROLLER_AXIS_RIGHTY:  return GetRightStick().y;
    case SDL_CONTROLLER_AXIS_TRIGGERLEFT:  return GetLeftTrigger();
    case SDL_CONTROLLER_AXIS_TRIGGERRIGHT: return GetRightTrigger();
    default: return 0.0f;
    }
}

// ========================= InputSystem =========================

/**
 * @brief 入力システム初期化
 * @return 成功時true
 */
bool InputSystem::Initialize()
{
    mState.Keyboard.mCurrState = SDL_GetKeyboardState(nullptr);
    std::memset(mState.Keyboard.mPrevState, 0, SDL_NUM_SCANCODES);

    mState.Mouse.mCurrButtons = 0;
    mState.Mouse.mPrevButtons = 0;
    mState.Mouse.mIsRelative = false;
    mState.Mouse.mMousePos = Vector2::Zero;
    mState.Mouse.mScrollWheel = Vector2::Zero;

    mController = SDL_GameControllerOpen(0);
    mState.Controller.mIsConnected = (mController != nullptr);
    std::memset(mState.Controller.mCurrButtons, 0, SDL_CONTROLLER_BUTTON_MAX);
    std::memset(mState.Controller.mPrevButtons, 0, SDL_CONTROLLER_BUTTON_MAX);
    mState.Controller.mLeftTrigger = 0.0f;
    mState.Controller.mRightTrigger = 0.0f;
    mState.Controller.mLeftStick = Vector2::Zero;
    mState.Controller.mRightStick = Vector2::Zero;

    return true;
}

/**
 * @brief 入力システム終了処理
 */
void InputSystem::Shutdown()
{
    if (mController)
    {
        SDL_GameControllerClose(mController);
        mController = nullptr;
    }
}

/**
 * @brief 更新前の状態保存
 */
void InputSystem::PrepareForUpdate()
{
    std::memcpy(mState.Keyboard.mPrevState, mState.Keyboard.mCurrState, SDL_NUM_SCANCODES);
    mState.Mouse.mPrevButtons = mState.Mouse.mCurrButtons;
    mState.Mouse.mIsRelative = false;
    mState.Mouse.mScrollWheel = Vector2::Zero;
    std::memcpy(mState.Controller.mPrevButtons, mState.Controller.mCurrButtons, SDL_CONTROLLER_BUTTON_MAX);
}

/**
 * @brief 入力状態の更新
 */
void InputSystem::Update()
{
    int x = 0, y = 0;
    if (mState.Mouse.mIsRelative)
        mState.Mouse.mCurrButtons = SDL_GetRelativeMouseState(&x, &y);
    else
        mState.Mouse.mCurrButtons = SDL_GetMouseState(&x, &y);

    mState.Mouse.mMousePos.x = static_cast<float>(x);
    mState.Mouse.mMousePos.y = static_cast<float>(y);

    if (mController)
    {
        for (int i = 0; i < SDL_CONTROLLER_BUTTON_MAX; i++)
            mState.Controller.mCurrButtons[i] = SDL_GameControllerGetButton(mController, static_cast<SDL_GameControllerButton>(i));

        mState.Controller.mLeftTrigger = Filter1D(SDL_GameControllerGetAxis(mController, SDL_CONTROLLER_AXIS_TRIGGERLEFT));
        mState.Controller.mRightTrigger = Filter1D(SDL_GameControllerGetAxis(mController, SDL_CONTROLLER_AXIS_TRIGGERRIGHT));

        x = SDL_GameControllerGetAxis(mController, SDL_CONTROLLER_AXIS_LEFTX);
        y = -SDL_GameControllerGetAxis(mController, SDL_CONTROLLER_AXIS_LEFTY);
        mState.Controller.mLeftStick = Filter2D(x, y);

        x = SDL_GameControllerGetAxis(mController, SDL_CONTROLLER_AXIS_RIGHTX);
        y = -SDL_GameControllerGetAxis(mController, SDL_CONTROLLER_AXIS_RIGHTY);
        mState.Controller.mRightStick = Filter2D(x, y);
    }
}

/**
 * @brief SDLイベント処理
 * @param event SDLイベント
 */
void InputSystem::ProcessEvent(SDL_Event& event)
{
    if (event.type == SDL_MOUSEWHEEL)
        mState.Mouse.mScrollWheel = Vector2(static_cast<float>(event.wheel.x), static_cast<float>(event.wheel.y));
}

/**
 * @brief 相対マウスモード設定
 * @param value 有効ならtrue
 */
void InputSystem::SetRelativeMouseMode(bool value)
{
    SDL_SetRelativeMouseMode(value ? SDL_TRUE : SDL_FALSE);
    mState.Mouse.mIsRelative = value;
}

/**
 * @brief 1軸入力のデッドゾーン処理
 * @param input 入力値
 * @return 正規化値
 */
float InputSystem::Filter1D(int input)
{
    constexpr int deadZone = 250;
    constexpr int maxValue = 30000;
    float retVal = 0.0f;
    int absValue = std::abs(input);
    if (absValue > deadZone)
    {
        retVal = static_cast<float>(absValue - deadZone) / (maxValue - deadZone);
        retVal = input > 0 ? retVal : -retVal;
        retVal = Math::Clamp(retVal, -1.0f, 1.0f);
    }
    return retVal;
}

/**
 * @brief 2軸入力のデッドゾーン処理
 * @param inputX X軸入力
 * @param inputY Y軸入力
 * @return 正規化ベクトル
 */
Vector2 InputSystem::Filter2D(int inputX, int inputY)
{
    constexpr float deadZone = 8000.0f;
    constexpr float maxValue = 30000.0f;
    Vector2 dir{ static_cast<float>(inputX), static_cast<float>(inputY) };
    float length = dir.Length();
    if (length < deadZone)
        dir = Vector2::Zero;
    else
    {
        float f = (length - deadZone) / (maxValue - deadZone);
        f = Math::Clamp(f, 0.0f, 1.0f);
        dir *= f / length;
    }
    return dir;
}

// --- アクション・アクシスマッピング定義部 ---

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

/**
 * @brief アクションマッピング用構造体
 */
struct _InputActionMap
{
    _InputType inputType; ///< 入力種別
    int code;             ///< キー/ボタン/軸コード
};

/**
 * @brief アクシスマッピング用構造体
 */
struct _InputAxisMap
{
    _InputType inputType; ///< 入力種別
    int code;             ///< キー/ボタン/軸コード
    float value;          ///< 軸値
};

//ActionMappings
static std::map<std::string, std::vector<_InputActionMap>> actionMappings =
{
    {
        "Jump",
        {
            {EKeyboard, SDL_SCANCODE_SPACE},
            {EMouse, _MouseButton::E_Left},
            {EController0, SDL_CONTROLLER_BUTTON_Y}
        }
    },
    {
        "Fire",
        {
            {EKeyboard, SDL_SCANCODE_C},
            {EMouse, _MouseButton::E_Right},
            {EController0, SDL_CONTROLLER_BUTTON_B},
        }
    },
    {
        "SceneNext",
        {
            {EKeyboard, SDL_SCANCODE_F1},
            {EController0, SDL_CONTROLLER_BUTTON_START},
        }
    }
};

//AxisMappings
static std::map<std::string, std::vector<_InputAxisMap>> axisMappings =
{
    {
        "MoveForward",
        {
            {EKeyboard, SDL_SCANCODE_W, 1.f},
            {EKeyboard, SDL_SCANCODE_S, -1.f},

            {EController0, SDL_CONTROLLER_AXIS_LEFTY, 1.f},
        }
    },
    {
        "MoveRight",
        {
            {EKeyboard, SDL_SCANCODE_D, 1.f},
            {EKeyboard, SDL_SCANCODE_A, -1.f},
            {EController0, SDL_CONTROLLER_AXIS_LEFTX, 1.f},
        }
    }
};

/**
 * @brief アクションマッピングの状態取得
 * @param actionName アクション名
 * @return ButtonState
 */
ButtonState InputSystem::GetActionMapingState(const std::string& actionName)
{
    ButtonState state = ENone;
    auto found = actionMappings.find(actionName);
    if (found != actionMappings.end()) {
        for (const auto& map : found->second) {
            switch (map.inputType) {
            case EKeyboard:
                state = mState.Keyboard.GetKeyState(static_cast<SDL_Scancode>(map.code));
                break;
            case EMouse:
                state = mState.Mouse.GetButtonState(map.code);
                break;
            case EController0:
                state = mState.Controller.GetButtonState(static_cast<SDL_GameControllerButton>(map.code));
                break;
            }
            if (state != ENone) break;
        }
    }
    return state;
}

/**
 * @brief アクシスマッピングの値取得
 * @param actionName アクション名
 * @return 軸の値
 */
float InputSystem::GetAxisMapingValue(const std::string& actionName)
{
    ButtonState state = ENone;
    float ret = 0.f;
    auto found = axisMappings.find(actionName);
    if (found != axisMappings.end()) {
        for (const auto& map : found->second) {
            switch (map.inputType) {
            case EKeyboard:
                state = mState.Keyboard.GetKeyState(static_cast<SDL_Scancode>(map.code));
                break;
            case EMouse:
                state = mState.Mouse.GetButtonState(map.code);
                break;
            case EController0:
                if (ret <= 0.001f)
                    ret = mState.Controller.GetStick(static_cast<SDL_GameControllerAxis>(map.code)) * map.value;
                break;
            }
            if (state != ENone) {
                ret = map.value;
                break;
            }
        }
    }
    return ret;
}
