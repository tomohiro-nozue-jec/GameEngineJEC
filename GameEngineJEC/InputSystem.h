// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// 
// Add Mapping By Tomohiro Nozue
// ----------------------------------------------------------------

#pragma once
#include <SDL/SDL_scancode.h>
#include <SDL/SDL_gamecontroller.h>
#include <SDL/SDL_mouse.h>
#include "JecMath.h"
#include <string>

/**
 * @brief ボタンの状態を表す列挙型
 */
enum ButtonState
{
	ENone,
	EPressed,
	EReleased,
	EHeld
};

/**
 * @brief キーボード入力の状態を管理するクラス
 */
class KeyboardState
{
public:
    friend class InputSystem;

    /**
     * @brief 指定キーが押されているか取得
     * @param keyCode SDLスキャンコード
     * @return 押されていればtrue
     */
    bool GetKeyValue(SDL_Scancode keyCode) const;

    /**
     * @brief 指定キーの状態を取得
     * @param keyCode SDLスキャンコード
     * @return ButtonState
     */
    ButtonState GetKeyState(SDL_Scancode keyCode) const;

private:
    /// 現在のキー状態
    const Uint8* mCurrState{nullptr};
    /// 前フレームのキー状態
    Uint8 mPrevState[SDL_NUM_SCANCODES]{};
};

/**
 * @brief マウス入力の状態を管理するクラス
 */
class MouseState
{
public:
    friend class InputSystem;

    /**
     * @brief マウス座標を取得
     */
    const Vector2& GetPosition() const { return mMousePos; }
    /**
     * @brief スクロールホイールの移動量を取得
     */
    const Vector2& GetScrollWheel() const { return mScrollWheel; }
    /**
     * @brief 相対モードかどうか
     */
    bool IsRelative() const { return mIsRelative; }

    /**
     * @brief 指定ボタンが押されているか
     */
    bool GetButtonValue(int button) const;
    /**
     * @brief 指定ボタンの状態を取得
     */
    ButtonState GetButtonState(int button) const;

private:
    /// マウス座標
    Vector2 mMousePos{};
    /// スクロールホイール移動量
    Vector2 mScrollWheel{};
    /// 現在のボタン状態
    Uint32 mCurrButtons{0};
    /// 前フレームのボタン状態
    Uint32 mPrevButtons{0};
    /// 相対モードか
    bool mIsRelative{false};
};

/**
 * @brief コントローラー入力の状態を管理するクラス
 */
class ControllerState
{
public:
    friend class InputSystem;

    bool GetButtonValue(SDL_GameControllerButton button) const;
    ButtonState GetButtonState(SDL_GameControllerButton button) const;

    const Vector2& GetLeftStick() const { return mLeftStick; }
    const Vector2& GetRightStick() const { return mRightStick; }
    float GetStick(SDL_GameControllerAxis code);
    float GetLeftTrigger() const { return mLeftTrigger; }
    float GetRightTrigger() const { return mRightTrigger; }
    bool GetIsConnected() const { return mIsConnected; }

private:
    /// 現在のボタン状態
    Uint8 mCurrButtons[SDL_CONTROLLER_BUTTON_MAX]{};
    /// 前フレームのボタン状態
    Uint8 mPrevButtons[SDL_CONTROLLER_BUTTON_MAX]{};
    /// 左スティック
    Vector2 mLeftStick{};
    /// 右スティック
    Vector2 mRightStick{};
    /// 左トリガー
    float mLeftTrigger{0.0f};
    /// 右トリガー
    float mRightTrigger{0.0f};
    /// 接続状態
    bool mIsConnected{false};
};

/**
 * @brief 入力状態をまとめた構造体
 */
struct InputState
{
    KeyboardState Keyboard;
    MouseState Mouse;
    ControllerState Controller;
};

/**
 * @brief 入力システムの管理クラス
 */
class InputSystem
{
public:
    /**
     * @brief 初期化
     */
    bool Initialize();
    /**
     * @brief 終了処理
     */
    void Shutdown();

    /**
     * @brief SDL_PollEvents前の準備
     */
    void PrepareForUpdate();
    /**
     * @brief SDL_PollEvents後の更新
     */
    void Update();
    /**
     * @brief SDLイベントの処理
     */
    void ProcessEvent(union SDL_Event& event);

    /**
     * @brief 入力状態の取得
     */
    const InputState& GetState() const { return mState; }

    /**
     * @brief マウスの相対モード設定
     */
    void SetRelativeMouseMode(bool value);

    /**
     * @brief アクション名からボタン状態を取得
     */
    ButtonState GetActionMapingState(const std::string& actionName);
    /**
     * @brief アクション名から軸値を取得
     */
    float GetAxisMapingValue(const std::string& actionName);

private:
    float Filter1D(int input);
    Vector2 Filter2D(int inputX, int inputY);

    /// 入力状態
    InputState mState{};
    /// SDLコントローラ
    SDL_GameController* mController{nullptr};
};
