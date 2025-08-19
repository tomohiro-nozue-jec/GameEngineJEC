    // ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Actor.h"
#include "Game.h"
#include "TargetComponent.h"
#include "JecMath.h"
#include "HUD.h"

/**
 * @brief ターゲット用コンポーネントのコンストラクタ
 */
TargetComponent::TargetComponent(Actor* owner, int updateOrder)
    : Component(owner)
{
    mOwner->GetGame()->GetHUD()->AddTargetComponent(this);
}

/**
 * @brief デストラクタ
 */
TargetComponent::~TargetComponent()
{
    mOwner->GetGame()->GetHUD()->RemoveTargetComponent(this);
}
