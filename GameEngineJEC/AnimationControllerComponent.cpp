// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Actor.h"
#include "Skeleton.h"
#include "SkeletalMeshComponent.h"
#include "StateMachine.h"
#include "AnimationControllerComponent.h"


//コンストラクタ
AnimationControllerComponent::AnimationControllerComponent(Actor* owner, int updateOrder)
	:StateMachineControllerComponent(owner, updateOrder)
{
}

//デストラクタ
AnimationControllerComponent::~AnimationControllerComponent()
{
}

void AnimationControllerComponent::InitAnimationController(const Skeleton* skeleton, SkeletalMeshComponent* skeleMechSomp)
{
	mSkeleton = skeleton;
	mSkeleMechComp = skeleMechSomp;
}
