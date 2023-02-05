#include "GameEngineJec.h"
#include "EnemyAIStateMachine.h"
#include "EnemyComponent.h"

void EnemyAI00::Update(float deltaTime)
{

	auto targetName = mOwner->GetParam<std::string>("TargetActorName");	
	auto target= mOwner->GetOwner()->GetGame()->FindActor(targetName);
	if (target)
	{
		auto dir = (mOwner->GetOwner()->GetPosition() - target->GetPosition());
		if (dir.Length() < 200.f)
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
	auto targetName = mOwner->GetParam<std::string>("TargetActorName");
	auto target = mOwner->GetOwner()->GetGame()->FindActor(targetName);
	if (target)
	{
		auto dir = (target->GetPosition() - mOwner->GetOwner()->GetPosition());
		if (dir.Length() >= 200.f)
		{
			mOwner->ChangeState("AI00");
			printf("AIState:AI00\n");
		}

		auto ec = mOwner->GetOwner()->GetComponent<EnemyComponent>();
		ec->mTargetPos = target->GetPosition();
	}
}

void EnemyAI01::OnEnter()
{
}

void EnemyAI01::OnExit()
{
}