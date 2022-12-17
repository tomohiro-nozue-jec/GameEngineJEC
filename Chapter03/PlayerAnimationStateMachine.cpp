#include "GameEngineJec.h"
#include "PlayerAnimationStateMachine.h"


void AniamtionIdle::Update(float deltaTime)
{
	float speed = any_cast<float>(mOwner->mBlackBoard["Speed"]);

	if (speed > 0.001f)
	{
		mOwner->ChangeState("Walk");
		printf("Walk");
	}
	else if (speed < 0.f)
	{
		mOwner->ChangeState("Back");
		printf("Back");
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
	float speed = any_cast<float>(mOwner->mBlackBoard["Speed"]);

	if (speed >= 400.f)
	{
		mOwner->ChangeState("Run");
		printf("Run");
	}
	else if (speed < 0.f)
	{
		mOwner->ChangeState("Back");
		printf("Back");
	}
	else if (speed < 0.001f)
	{
		mOwner->ChangeState("Idle");
		printf("Idle");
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
	float speed = any_cast<float>(mOwner->mBlackBoard["Speed"]);

	if (speed < 400.f)
	{
		mOwner->ChangeState("Walk");
		printf("Walk");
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
	float speed = any_cast<float>(mOwner->mBlackBoard["Speed"]);

	if (speed > 0.001f)
	{
		mOwner->ChangeState("Walk");
		printf("Walk");
	}
	else if (speed > 0.f)
	{
		mOwner->ChangeState("Idle");
		printf("Idle");
	}
}
void AniamtionBack::OnEnter()
{
	mOwner->GetSkeletalMeshComponent()->PlayAnimation(mAnim, 0.f);
}

void AniamtionBack::OnExit()
{
}