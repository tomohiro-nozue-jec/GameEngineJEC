#pragma once
#include "GameEngineJEC.h"

class EnemyAttackAIStateMachine : public AIStateMachine
{
public:
	EnemyAttackAIStateMachine(class AIControllerComponent* owner)
		:AIStateMachine(owner)
		, mpPawn(nullptr)
		, mTimer(0.f)
	{ }

	// Override with behaviors for this state
	void Update(float deltaTime) override;
	void OnEnter() override;
	void OnExit() override;

	const char* GetName() const override
	{
		return "EnemyAttackAIStateMachine";
	}

private:
	//PawnActorのポインタ
	class EnemyActor* mpPawn;

	//タイマー
	float mTimer;
};

