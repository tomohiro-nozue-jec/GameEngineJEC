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
 * @brief 静的平面コライダーコンポーネント
 */
class StaticPlaneColliderComponent : public ColliderComponent
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    StaticPlaneColliderComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    ~StaticPlaneColliderComponent();

    /**
     * @brief 衝突オブジェクト初期化
     * @param center 中心座標
     * @param normal 법線ベクトル
     * @param constant 定数
     */
    void InitCollisionObject(const class Vector3& center, const class Vector3& normal, float constant) override;

private:
    // メンバ変数なし
};
