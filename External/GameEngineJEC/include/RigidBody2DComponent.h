// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"
#include "JecMath.h"
#include "box2d.h"

/**
 * @brief 2Dリジッドボディコンポーネント
 */
class RigidBody2DComponent : public Component
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    RigidBody2DComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    ~RigidBody2DComponent();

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
     * @brief 線形ファクター設定
     * @param vec ファクター
     */
    void SetLinearFactor(const Vector2& vec);

    /**
     * @brief 角ファクター設定
     * @param vec ファクター
     */
    void SetAngularFactor(const Vector2& vec);

    /**
     * @brief 重力設定
     * @param vec 重力ベクトル
     */
    void SetGravity(const Vector2& vec);

    /**
     * @brief 質量設定
     * @param mass 質量
     */
    void SetMass(float mass) { mMass = mass; }

    /**
     * @brief 力を加える
     * @param force 力
     * @param pos 作用点
     */
    void ApplyForce(const Vector2& force, const Vector2& pos = Vector2::Zero);

    /**
     * @brief 中心インパルスを加える
     * @param force インパルス
     */
    void ApplyCentralImpulse(const Vector2& force);

    /**
     * @brief 線形速度設定
     * @param vec 速度
     */
    void SetLinearVelocity(const Vector2& vec);

private:
    /**
     * @brief 2Dコライダーコンポーネント
     */
    class Collider2DComponent* mpC2dc;

    /**
     * @brief 中心座標
     */
    Vector3 mCenter;

    /**
     * @brief 質量
     */
    float mMass;

    /**
     * @brief 線形ファクター
     */
    Vector2 mLinearFactor;

    /**
     * @brief 角ファクター
     */
    Vector2 mAngularFactor;

    /**
     * @brief 重力
     */
    Vector2 mGravity;

    /**
     * @brief 力
     */
    Vector2 mForce;

    /**
     * @brief 力の作用点
     */
    Vector2 mForcePos;

    /**
     * @brief 線形速度
     */
    Vector2 mLinearVelocity;
};
