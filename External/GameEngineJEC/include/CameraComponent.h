// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "SceneComponent.h"
#include "JecMath.h"

/**
 * @brief カメラコンポーネント
 */
class CameraComponent : public SceneComponent
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    CameraComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief ビュー行列を設定
     * @param view ビュー行列
     */
    void SetViewMatrix(const Matrix4& view);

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

private:
    /**
     * @brief 注視対象アクターの位置からビュー行列を更新する
	 */
    void UpdateViewFromTransform();
};
