// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "BlockScriptComponent.h"
#include "Actor.h"
#include "Game.h"
#include "MeshComponent.h"

BlockScriptComponent::BlockScriptComponent(Actor* owner, int updateOrder)
:Component(owner, updateOrder)
	, mLife(2)
{
}

void BlockScriptComponent::OnCollisionEnter(const Collision& other)
{
	printf("BlockScriptComponent::OnCollisionEnter\n");

	mLife--;
	if (mLife < 0) {
		((GameMain*)mOwner->GetGame())->AddScore(1);
		mOwner->SetState(Actor::EDead);
	}
}

void BlockScriptComponent::OnTriggerEnter(const Collision& other)
{
	printf("BlockScriptComponent::OnTriggerEnter\n");
}

