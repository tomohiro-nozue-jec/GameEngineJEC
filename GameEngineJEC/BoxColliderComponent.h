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
 * @brief ボックス型コライダーコンポーネント
 */
class BoxColliderComponent : public ColliderComponent
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有するアクター
     * @param updateOrder 更新順序
     */
    BoxColliderComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    ~BoxColliderComponent();

    /**
     * @brief 衝突オブジェクトの初期化
     * @param center 中心座標
     * @param x Xサイズ
     * @param y Yサイズ
     * @param z Zサイズ
     */
    void InitCollisionObject(const class Vector3& center, float x, float y, float z) override;

private:
    // メンバ変数なし
};
