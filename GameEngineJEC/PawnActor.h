// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2025 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

#include "Actor.h"
#include "CharacterMoveComponent.h"

/**
 * @brief プレイヤーやAIが操作可能なアクター基底クラス
 * 移動・入力・コントローラー連携などの機能を提供
 */
class PawnActor : public Actor
{
public:
	/**
	 * @brief コンストラクタ
	 * @param game Gameインスタンスのポインタ
	 * @param parent 親アクター（nullptr可）
	 */
	PawnActor(class Game* game, Actor* parent = nullptr);

	/**
	 * @brief デストラクタ
	 */
	~PawnActor();

	/**
	 * @brief コントローラーを設定
	 * @param pController ControllerActorポインタ
	 */
	void SetController(class ControllerActor* pController) { mpControllerActor = pController; }

	/**
	 * @brief キャラクターのコリジョン初期化
	 * @param stepHeight 段差乗り越え高さ
	 * @param slopeRadians 最大傾斜角（ラジアン）
	 */
	void InitCollisionObject(float stepHeight = 0.5, float slopeRadians = Math::ToRadians(45.0))
	{
		mpCharMoveComp->InitCollisionObject(stepHeight, slopeRadians);
	}

	/**
	 * @brief 移動方向を設定
	 * @param walkDirection 移動ベクトル
	 */
	void SetWalkDirection(const Vector3& walkDirection) { mpCharMoveComp->SetWalkDirection(walkDirection); }

	/**
	 * @brief 角速度(ラディアン)を設定
	 * @param velocity 角速度ベクトル
	 */
	void SetAngularVelocity(const Vector3& velocity) { mpCharMoveComp->SetAngularVelocity(velocity); }

	/**
	 * @brief 落下速度を設定
	 * @param fallSpeed 落下速度
	 */
	void SetFallSpeed(float fallSpeed) { mpCharMoveComp->SetFallSpeed(fallSpeed); }

	/**
	 * @brief 反発係数を設定
	 * @param rest 反発係数
	 */
	void SetRestitution(float rest) { mpCharMoveComp->SetRestitution(rest); }

	/**
	 * @brief 重力ベクトルを設定
	 * @param gravity 重力ベクトル
	 */
	void SetGravity(const Vector3& gravity) { mpCharMoveComp->SetGravity(gravity); }

	/**
	 * @brief 地面に接地しているか判定
	 * @return 接地していればtrue
	 */
	bool OnGround() const { return mpCharMoveComp->OnGround(); }

	/**
	 * @brief インパルス（瞬間的な力）を加える
	 * @param v インパルスベクトル
	 */
	void ApplyImpulse(const Vector3& v) { mpCharMoveComp->ApplyImpulse(v); }

	/**
	 * @brief 線形速度を取得
	 * @return 線形速度ベクトル
	 */
	const Vector3 GetLinearVelocity() const { return mpCharMoveComp->GetLinearVelocity(); }

	/**
	 * @brief コントローラー取得
	 * @return ControllerActorポインタ
	 */
	class ControllerActor* GetController() { return mpControllerActor; }

	/**
	 * @brief 入力コンポーネント取得
	 * @return InputComponentポインタ
	 */
	class InputComponent* GetInputComponent() { return mpInputComponent; }

	/**
	 * @brief 移動入力を加算
	 * @param moveInput 移動ベクトル
	 */
	void AddMovementInput(const Vector3& moveInput);

	/**
	 * @brief プレイヤー用入力コンポーネントのセットアップ
	 * @param inputComponent 入力コンポーネント
	 */
	virtual void SetUpPlayerInputComponent(class InputComponent* inputComponent) {};

	/**
	 * @brief コントローラーによる操作開始
	 */
	virtual void Possess();

	/**
	 * @brief コントローラーによる操作解除
	 */
	virtual void UnPossess() {};

private:
	/**
	 * @brief コントローラーのポインタ
	 */
	class ControllerActor* mpControllerActor;

	/**
	 * @brief 入力コンポーネント生成済みフラグ
	 */
	bool mbInputComponentCreated;

protected:
	/**
	 * @brief キャラクター移動コンポーネント
	 */
	class CharacterMoveComponent* mpCharMoveComp;

	/**
	 * @brief 入力コンポーネント
	 */
	class InputComponent* mpInputComponent;
};