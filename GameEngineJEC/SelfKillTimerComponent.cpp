// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "SelfKillTimerComponent.h"
#include "Actor.h"
#include "Game.h"
#include "MeshComponent.h"

/**
 * @brief 一定時間後に自身を破棄するタイマーコンポーネントのコンストラクタ
 */
SelfKillTimerComponent::SelfKillTimerComponent(Actor* owner, int updateOrder)
    : Component(owner, updateOrder)
    , mLifeTimer(5.f)
{
}

void SelfKillTimerComponent::Update(float deltaTime)
{
	mLifeTimer -= deltaTime;
	if( mLifeTimer <0.f )
		mOwner->SetState(Actor::EDead);
}
