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
 * @brief シリンダー型コライダーコンポーネント
 */
class CylinderColliderComponent : public ColliderComponent
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    CylinderColliderComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    ~CylinderColliderComponent();

    /**
     * @brief 衝突オブジェクト初期化
     * @param size サイズベクトル
     * @param radius 半径
     * @param height 高さ
     */
    void InitCollisionObject(const class Vector3& size, float radius, float height) override;

private:
    // メンバ変数なし
};
