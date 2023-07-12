#include "GameEngineJec.h"
#include "PlayerAnimationStateMachine.h"


void AniamtionIdle::Update(float deltaTime)
{
	float speed = mOwner->GetParam<float>("Speed");

	if (speed > 0.001f)
	{
		mOwner->ChangeState("Walk");
		printf("AniamtionState:Walk\n");
	}
	else if (speed < 0.f)
	{
		mOwner->ChangeState("Back");
		printf("AniamtionState:Back\n");
	}
}

void AniamtionIdle::OnEnter()
{
	mOwner->GetSkeletalMeshComponent()->PlayAnimation(mAnim);
}

void AniamtionIdle::OnExit()
{
}

void AniamtionWalk::Update(float deltaTime)
{
	float speed= mOwner->GetParam<float>("Speed");

	if (speed >= 400.f)
	{
		mOwner->ChangeState("Run");
		printf("AniamtionState:Run\n");
	}
	else if (speed < 0.f)
	{
		mOwner->ChangeState("Back");
		printf("AniamtionState:Back\n");
	}
	else if (speed < 0.001f)
	{
		mOwner->ChangeState("Idle");
		printf("AniamtionState:Idle\n");
	}
}

void AniamtionWalk::OnEnter()
{
	mOwner->GetSkeletalMeshComponent()->PlayAnimation(mAnim);
}

void AniamtionWalk::OnExit()
{
}

void AniamtionRun::Update(float deltaTime)
{
	float speed = mOwner->GetParam<float>("Speed");

	if (speed < 400.f)
	{
		mOwner->ChangeState("Walk");
		printf("AniamtionState:Walk\n");
	}
}
void AniamtionRun::OnEnter()
{
	mOwner->GetSkeletalMeshComponent()->PlayAnimation(mAnim, 1.5f);
}

void AniamtionRun::OnExit()
{
}

void AniamtionBack::Update(float deltaTime)
{
	float speed = mOwner->GetParam<float>("Speed");

	if (speed > 0.001f)
	{
		mOwner->ChangeState("Walk");
		printf("AniamtionState:Walk\n");
	}
	else if (speed > 0.f)
	{
		mOwner->ChangeState("Idle");
		printf("AniamtionState:Idle\n");
	}
}
void AniamtionBack::OnEnter()
{
	mOwner->GetSkeletalMeshComponent()->PlayAnimation(mAnim, 0.f);
}

void AniamtionBack::OnExit()
{
}
