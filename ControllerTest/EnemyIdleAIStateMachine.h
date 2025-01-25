#pragma once
#include "GameEngineJEC.h"

class EnemyIdleAIStateMachine : public AIStateMachine
{
public:
	EnemyIdleAIStateMachine(class AIControllerComponent* owner)
		:AIStateMachine(owner)
		, mpPawn(nullptr)
		, mTargetActorName("")
		, mTimer(0.f)
	{ }

	// Override with behaviors for this state
	void Update(float deltaTime) override;
	void OnEnter() override;
	void OnExit() override;

	const char* GetName() const override
	{
		return "EnemyIdleAIStateMachine";
	}

private:
	//PawnActorのポインタ
	class EnemyActor* mpPawn;

	//ターゲットアクターの名前
	std::string mTargetActorName;

	//タイマー
	float mTimer;
};
