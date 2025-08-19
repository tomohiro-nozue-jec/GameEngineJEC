// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "CameraComponent.h"

/**
 * @brief 追従カメラコンポーネント
 */
class FollowCamera : public CameraComponent
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    FollowCamera(class Actor* owner, int updateOrder = 100);

    /**
     * @brief 更新後処理
     * @param deltaTime 経過時間
     */
    void UpdateAfter(float deltaTime) override;

    /**
     * @brief 理想位置へスナップ
     */
    void SnapToIdeal();

    /**
     * @brief 水平距離設定
     * @param dist 距離
     */
    void SetHorzDist(float dist) { mHorzDist = dist; }

    /**
     * @brief 垂直距離設定
     * @param dist 距離
     */
    void SetVertDist(float dist) { mVertDist = dist; }

    /**
     * @brief ターゲット距離設定
     * @param dist 距離
     */
    void SetTargetDist(float dist) { mTargetDist = dist; }

    /**
     * @brief スプリング定数設定
     * @param spring スプリング定数
     */
    void SetSpringConstant(float spring) { mSpringConstant = spring; }

private:
    /**
     * @brief カメラ位置計算
     * @return カメラ位置
     */
    Vector3 ComputeCameraPos() const;

    /**
     * @brief 実際のカメラ位置
     */
    Vector3 mActualPos;

    /**
     * @brief カメラ速度
     */
    Vector3 mVelocity;

    /**
     * @brief 水平追従距離
     */
    float mHorzDist;

    /**
     * @brief 垂直追従距離
     */
    float mVertDist;

    /**
     * @brief ターゲット距離
     */
    float mTargetDist;

    /**
     * @brief スプリング定数
     */
    float mSpringConstant;
};
