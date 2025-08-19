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
 * @brief 球型コライダーコンポーネント
 */
class SphereColliderComponent : public ColliderComponent
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    SphereColliderComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    ~SphereColliderComponent();

    /**
     * @brief 衝突オブジェクト初期化
     * @param center 中心座標
     * @param radius 半径
     */
    void InitCollisionObject(const class Vector3& center, float radius) override;

private:
    // メンバ変数なし
};
