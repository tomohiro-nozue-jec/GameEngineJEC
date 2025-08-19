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
 * @brief カプセル型コライダーコンポーネント
 */
class CapsuleColliderComponent : public ColliderComponent
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    CapsuleColliderComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    ~CapsuleColliderComponent();

    /**
     * @brief 衝突オブジェクトの初期化
     * @param center 中心座標
     * @param radius 半径
     * @param height 高さ
     */
    void InitCollisionObject(const class Vector3& center, float radius, float height) override;

private:
    // メンバ変数なし
};
