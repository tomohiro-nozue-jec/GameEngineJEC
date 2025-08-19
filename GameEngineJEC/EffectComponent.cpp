// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2021 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "EffectComponent.h"
#include "Actor.h"
#include "Game.h"
#include "EffectSystem.h"
#include <Effekseer.h>

/**
 * @brief エフェクトコンポーネントのコンストラクタ
 */
EffectComponent::EffectComponent(Actor* owner, int updateOrder, SceneComponent* parent)
    : SceneComponent(owner, updateOrder, parent)
    , mEffect(-1)
{
    mOwner->GetGame()->GetEffectSystem()->AddEffectComp(this);
}

/**
 * @brief デストラクタ
 */
EffectComponent::~EffectComponent()
{
    mOwner->GetGame()->GetEffectSystem()->RemoveEffectComp(this);
}

/**
 * @brief 更新処理
 */
void EffectComponent::Update(float deltaTime)
{
    if (mEffect >= 0) {
        Effekseer::Matrix43 rotMat43;
        rotMat43.RotationXYZ(Math::ToRadians(90.f), 0, Math::ToRadians(90.f));

        auto worldMat = mOwner->GetWorldTransform();
        Effekseer::Matrix43 worldMat43;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 3; j++) {
                worldMat43.Value[i][j] = mWorldTransform.mat[i][j];
            }
        }
        Effekseer::Matrix43::Multiple(worldMat43, rotMat43, worldMat43);
        mOwner->GetGame()->GetEffectSystem()->SetEffectMatrix(mEffect, worldMat43);
    }
}

/**
 * @brief ワールド変換更新時の処理
 */
void EffectComponent::OnUpdateWorldTransform()
{
    if (mEffect >= 0) {
        Effekseer::Matrix43 rotMat43;
        rotMat43.RotationXYZ(Math::ToRadians(90.f), 0, Math::ToRadians(90.f));

        Effekseer::Matrix43 worldMat43;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 3; j++) {
                worldMat43.Value[i][j] = mWorldTransform.mat[i][j];
            }
        }
        Effekseer::Matrix43::Multiple(worldMat43, rotMat43, worldMat43);
        mOwner->GetGame()->GetEffectSystem()->SetEffectMatrix(mEffect, worldMat43);
    }
}
