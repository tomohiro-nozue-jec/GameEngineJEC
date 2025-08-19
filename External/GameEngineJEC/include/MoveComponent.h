// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"

/**
 * @brief 移動コンポーネント
 */
class MoveComponent : public Component
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    MoveComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief 更新処理
     * @param deltaTime 経過時間
     */
    void Update(float deltaTime) override;

    /**
     * @brief 角速度取得
     * @return 角速度
     */
    float GetAngularSpeed() const { return mAngularSpeed; }

    /**
     * @brief 前進速度取得
     * @return 前進速度
     */
    float GetForwardSpeed() const { return mForwardSpeed; }

    /**
     * @brief 横移動速度取得
     * @return 横移動速度
     */
    float GetStrafeSpeed() const { return mStrafeSpeed; }

    /**
     * @brief 角速度設定
     * @param speed 角速度
     */
    void SetAngularSpeed(float speed) { mAngularSpeed = speed; }

    /**
     * @brief 前進速度設定
     * @param speed 前進速度
     */
    void SetForwardSpeed(float speed) { mForwardSpeed = speed; }

    /**
     * @brief 横移動速度設定
     * @param speed 横移動速度
     */
    void SetStrafeSpeed(float speed) { mStrafeSpeed = speed; }

protected:
    /**
     * @brief 角速度
     */
    float mAngularSpeed;

    /**
     * @brief 前進速度
     */
    float mForwardSpeed;

    /**
     * @brief 横移動速度
     */
    float mStrafeSpeed;
};
