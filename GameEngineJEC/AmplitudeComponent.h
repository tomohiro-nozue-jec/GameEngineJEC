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

/**
 * @brief 振幅コンポーネント
 */
class AmplitudeComponent : public Component
{
public:
    /**
     * @brief コンストラクタ
     * @param owner アクターインスタンスのポインタ
     * @param updateOrder 更新処理の優先順位
     */
    AmplitudeComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief 更新処理
     * @param deltaTime 経過時間
     */
    void Update(float deltaTime) override;

    /**
     * @brief 振動数を設定
     * @param frequency 振動数
     */
    void SetFrequency(float frequency) { mFrequency = frequency; }

    /**
     * @brief 振幅を設定
     * @param amplitude 振幅ベクトル
     */
    void SetAmplitude(const Vector3& amplitude) { mAmplitude = amplitude; }

protected:
    /**
     * @brief 現在の回転
     */
    Quaternion mRot;

    /**
     * @brief 現在の位置
     */
    Vector3 mPos;

    /**
     * @brief タイマー
     */
    float mTimer;

    /**
     * @brief 振動数（1秒間に往復する回数）
     */
    float mFrequency;

    /**
     * @brief 振幅
     */
    Vector3 mAmplitude;
};
