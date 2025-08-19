// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "ColliderComponent.h"
#include "JecMath.h"

/**
 * @brief キャラクター移動コンポーネント
 */
class CharacterMoveComponent : public Component
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    CharacterMoveComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    ~CharacterMoveComponent();

    /**
     * @brief 初期化処理
     */
    void Start() override;

    /**
     * @brief 更新処理
     * @param deltaTime 経過時間
     */
    void Update(float deltaTime) override;

    /**
     * @brief 更新後処理
     * @param deltaTime 経過時間
     */
    void UpdateAfter(float deltaTime) override;

    /**
     * @brief 歩行方向を設定
     * @param walkDirection 歩行ベクトル
     */
    void SetWalkDirection(const Vector3& walkDirection);

    /**
     * @brief 角速度を設定
     * @param velocity 角速度ベクトル
     */
    void SetAngularVelocity(const Vector3& velocity);

    /**
     * @brief 落下速度を設定
     * @param fallSpeed 落下速度
     */
    void SetFallSpeed(float fallSpeed);

    /**
     * @brief 反発係数を設定
     * @param rest 反発係数
     */
    void SetRestitution(float rest);

    /**
     * @brief 重力を設定
     * @param gravity 重力ベクトル
     */
    void SetGravity(const Vector3& gravity);

    /**
     * @brief 位置再計算
     */
    void ReloadTranslate();

    /**
     * @brief 地面に接地しているか
     * @return 接地していればtrue
     */
    bool OnGround() const;

    /**
     * @brief インパルスを加える
     * @param v インパルスベクトル
     */
    void ApplyImpulse(const Vector3& v);

    /**
     * @brief 現在の線形速度を取得
     * @return 線形速度
     */
    const Vector3 GetLinearVelocity() const;

    /**
     * @brief 入力ベクトルを加算
     * @param inputVector 入力ベクトル
     */
    void AddInputVector(const Vector3& inputVector);

    /**
     * @brief 入力ベクトルを取得
     * @return 入力ベクトル
     */
    const Vector3 GetInputVector() const { return inputVector; }

    /**
     * @brief 衝突オブジェクト初期化
     * @param stepHeight 段差高さ
     * @param slopeRadians 最大傾斜角
     */
    void InitCollisionObject(float stepHeight = 0.5, float slopeRadians = Math::ToRadians(45.0));

protected:
    /**
     * @brief キャラクターコントローラ
     */
    class btKinematicCharacterController* mpCharacterController;

    /**
     * @brief コライダーコンポーネント
     */
    class ColliderComponent* mpColliderComponent;

    /**
     * @brief 段差高さ
     */
    float mStepHeight;

    /**
     * @brief 最大傾斜角
     */
    float mSlopeRadians;

    /**
     * @brief 入力ベクトル
     */
    Vector3 inputVector;
};
