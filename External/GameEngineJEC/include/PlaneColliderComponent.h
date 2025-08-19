// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "ColliderComponent.h"

/**
 * @brief 平面コライダーコンポーネント
 */
class PlaneColliderComponent : public ColliderComponent
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    PlaneColliderComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    ~PlaneColliderComponent();

    /**
     * @brief 衝突オブジェクト初期化
     * @param center 中心座標
     * @param x X成分
     * @param y Y成分
     */
    void InitCollisionObject(const class Vector3& center, float x, float y) override;

private:
    // メンバ変数なし
};
