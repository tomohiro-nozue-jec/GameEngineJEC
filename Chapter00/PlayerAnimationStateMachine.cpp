#include "GameEngineJec.h"
#include "PlayerAnimationStateMachine.h"


void AniamtionIdle::Update(float deltaTime)
{
	float speed = mOwner->GetParam<float>("Speed");
	bool isGround = mOwner->GetParam<bool>("IsGround");

	if (!isGround)
	{
		mOwner->ChangeState("JumpDown");
		printf("AniamtionState:Jumpうほ\n");
	}
	else if (speed > 0.001f)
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
	float speed = mOwner->GetParam<float>("Speed");
	mOwner->GetSkeletalMeshComponent()->PlayAnimation(mAnim, speed/400.f);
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
	float speed = mOwner->GetParam<float>("Speed");
	mOwner->GetSkeletalMeshComponent()->PlayAnimation(mAnim, speed / 400.f);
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
	else if (speed >= -0.001f)
	{
		mOwner->ChangeState("Idle");
		printf("AniamtionState:Idle\n");
	}
}
void AniamtionBack::OnEnter()
{
	float speed = mOwner->GetParam<float>("Speed");
	if (speed < 0.f)
		speed *= -1.f;
	mOwner->GetSkeletalMeshComponent()->PlayAnimation(mAnim, speed / 400.f);
}

void AniamtionBack::OnExit()
{
}

void AniamtionJumpUp::Update(float deltaTime)
{
	bool isGround = mOwner->GetParam<bool>("IsGround");

	if (isGround)
	{
		mOwner->ChangeState("Idle");
		mOwner->GetSkeletalMeshComponent()->SetIsLoop(true);
		printf("AniamtionState:Idle\n");
	}
}
void AniamtionJumpUp::OnEnter()
{
	mOwner->GetSkeletalMeshComponent()->PlayAnimation(mAnim);
}

void AniamtionJumpUp::OnExit()
{
	mOwner->GetSkeletalMeshComponent()->SetIsLoop(true);
}

void AniamtionJumpDown::Update(float deltaTime)
{
	bool isGround = mOwner->GetParam<bool>("IsGround");

	if (isGround)
	{
		mOwner->ChangeState("Idle");
		printf("AniamtionState:Idle\n");
	}
}
void AniamtionJumpDown::OnEnter()
{
	mOwner->GetSkeletalMeshComponent()->PlayAnimation(mAnim);
	mOwner->GetSkeletalMeshComponent()->SetIsLoop(false);
}

void AniamtionJumpDown::OnExit()
{
	mOwner->GetSkeletalMeshComponent()->SetIsLoop(true);
}
