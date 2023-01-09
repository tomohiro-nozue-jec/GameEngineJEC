#include "GameEngineJec.h"
#include "EnemyAIStateMachine.h"


void EnemyAI00::Update(float deltaTime)
{
	float distance = mOwner->GetParam<float>("Distance");

	if (distance < 200.f)
	{
		mOwner->ChangeState("AI01");
		printf("AI01");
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
	float distance = mOwner->GetParam<float>("Distance");

	if (distance >= 200.f)
	{
		mOwner->ChangeState("AI00");
		printf("AI00");
	}
}

void EnemyAI01::OnEnter()
{
}

void EnemyAI01::OnExit()
{
}