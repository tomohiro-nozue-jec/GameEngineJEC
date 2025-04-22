#pragma once
#include "GameEngineJEC.h"

class EnemyPatrolAIStateMachine : public AIStateMachine
{
public:
	EnemyPatrolAIStateMachine(class AIControllerComponent* owner)
		:AIStateMachine(owner)
		, mpPawn(nullptr)
		, mTargetActorName("")
		, mTargetPos(Vector3::Zero)
	{ }

	// Override with behaviors for this state
	void Update(float deltaTime) override;
	void OnEnter() override;
	void OnExit() override;

	const char* GetName() const override
	{
		return "EnemyPatrolAIStateMachine";
	}

private:
	//PawnActorのポインタ
	class EnemyActor* mpPawn;

	//ターゲットアクターの名前
	std::string mTargetActorName;

	//巡回目標位置
	Vector3 mTargetPos;
};

