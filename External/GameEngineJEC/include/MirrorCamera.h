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
 * @brief ミラーカメラコンポーネント
 */
class MirrorCamera : public CameraComponent
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    MirrorCamera(class Actor* owner, int updateOrder = 100);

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

private:
    /**
     * @brief カメラ位置計算
     * @return カメラ位置
     */
    Vector3 ComputeCameraPos() const;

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
};
