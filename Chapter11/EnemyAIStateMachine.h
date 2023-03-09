#pragma once
#include "GameEngineJEC.h"

class EnemyAiPatrol : public AIStateMachine
{
public:
	EnemyAiPatrol(class AIControllerComponent* owner, class Actor const* target = nullptr)
		:AIStateMachine(owner, target)
	{ }

	// Override with behaviors for this state
	void Update(float deltaTime) override;
	void OnEnter() override;
	void OnExit() override;

	const char* GetName() const override
	{
		return "Patrol";
	}
};

class EnemyAiAttack : public AIStateMachine
{
public:
	EnemyAiAttack(class AIControllerComponent* owner, class Actor const* target = nullptr)
		:AIStateMachine(owner, target)
	{ }

	// Override with behaviors for this state
	void Update(float deltaTime) override;
	void OnEnter() override;
	void OnExit() override;

	const char* GetName() const override
	{
		return "Attack";
	}

	float mRecastTimer;
};