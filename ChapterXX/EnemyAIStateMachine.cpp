#include "GameEngineJec.h"
#include "EnemyAIStateMachine.h"


void EnemyAI00::Update(float deltaTime)
{

	auto target = mOwner->GetParam<FollowActor*>("TargetActor");
	if (target)
	{
		float distance = (mOwner->GetOwner()->GetPosition() - target->GetPosition()).Length();

		if (distance < 200.f)
		{
			mOwner->ChangeState("AI01");
			printf("AIState:AI01\n");
		}
	}
}

void EnemyAI00::OnEnter()
{
}

void EnemyAI00::OnExit()
{
}

void EnemyAI01::Update(float deltaTime)
{
	auto target = mOwner->GetParam<FollowActor*>("TargetActor");
	if (target)
	{
		float distance = (mOwner->GetOwner()->GetPosition() - target->GetPosition()).Length();

		if (distance >= 200.f)
		{
			mOwner->ChangeState("AI00");
			printf("AIState:AI00\n");
		}
	}
}

void EnemyAI01::OnEnter()
{
}

void EnemyAI01::OnExit()
{
}
