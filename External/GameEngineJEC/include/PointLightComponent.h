// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "JecMath.h"
#include "Component.h"

/**
 * @brief 点光源コンポーネント
 */
class PointLightComponent : public Component
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    PointLightComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    ~PointLightComponent();

    /**
     * @brief 点光源描画
     * @param shader シェーダ
     * @param mesh メッシュ
     */
    void Draw(class Shader* shader, class Mesh* mesh);

    /**
     * @brief 拡散色
     */
    Vector3 mDiffuseColor;

    /**
     * @brief 内半径
     */
    float mInnerRadius;

    /**
     * @brief 外半径
     */
    float mOuterRadius;
};
