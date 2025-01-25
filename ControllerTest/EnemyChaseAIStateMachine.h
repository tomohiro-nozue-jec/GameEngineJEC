#pragma once
#include "GameEngineJEC.h"

class EnemyChaseAIStateMachine : public AIStateMachine
{
public:
	EnemyChaseAIStateMachine(class AIControllerComponent* owner)
		:AIStateMachine(owner)
		, mpPawn(nullptr)
		, mTargetActorName("")
	{ }

	// Override with behaviors for this state
	void Update(float deltaTime) override;
	void OnEnter() override;
	void OnExit() override;

	const char* GetName() const override
	{
		return "EnemyChaseAIStateMachine";
	}

private:
	//PawnActorのポインタ
	class EnemyActor* mpPawn;

	//ターゲットアクターの名前
	std::string mTargetActorName;
};

