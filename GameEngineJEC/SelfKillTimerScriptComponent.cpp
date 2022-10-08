// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "SelfKillTimerScriptComponent.h"
#include "Actor.h"
#include "Game.h"
#include "MeshComponent.h"

SelfKillTimerScriptComponent::SelfKillTimerScriptComponent(Actor* owner, int updateOrder)
:Component(owner, updateOrder)
{
}

void SelfKillTimerScriptComponent::Update(float deltaTime)
{
	mLifeTimer--;
	if( mLifeTimer <0 )
		mOwner->SetState(Actor::EDead);
}
