// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Actor.h"
#include "AnimationStateMachine.h"
#include "AnimationControllerComponent.h"


void AniamtionWalk::Update(float deltaTime)
{
	Vector3 vecT = (mTargetActor->GetPosition() - mOwner->GetOwner()->GetPosition());
	vecT.Normalize();
	Vector3 vec = mOwner->GetOwner()->GetForward();
	
	if (Vector3::Dot(vecT, vec)>= 0.66)
	{
		mOwner->ChangeState("Attack");
		printf("Attack");
	}
}

void AniamtionWalk::OnEnter()
{
}

void AniamtionWalk::OnExit()
{
}

void AniamtionRun::Update(float deltaTime)
{
}

void AniamtionRun::OnEnter()
{
}

void AniamtionRun::OnExit()
{
}

void AniamtionRun::Update(float deltaTime)
{
	Vector3 vecT = (mTargetActor->GetPosition() - mOwner->GetOwner()->GetPosition());
	vecT.Normalize();
	Vector3 vec = mOwner->GetOwner()->GetForward();
	if (Vector3::Dot(vecT, vec) < 0.66)
	{
		mOwner->ChangeState("Patrol");
		printf("Patrol");
	}
}