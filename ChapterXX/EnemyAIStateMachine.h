#pragma once
#include "GameEngineJEC.h"

class EnemyAI00 : public AIStateMachine
{
public:
	EnemyAI00(class AIControllerComponent* owner, class Actor const* target = nullptr)
		:AIStateMachine(owner, target)
	{ }

	// Override with behaviors for this state
	void Update(float deltaTime) override;
	void OnEnter() override;
	void OnExit() override;

	const char* GetName() const override
	{
		return "AI00";
	}
};

class EnemyAI01 : public AIStateMachine
{
public:
	EnemyAI01(class AIControllerComponent* owner, class Actor const* target = nullptr)
		:AIStateMachine(owner, target)
	{ }

	// Override with behaviors for this state
	void Update(float deltaTime) override;
	void OnEnter() override;
	void OnExit() override;

	const char* GetName() const override
	{
		return "AI01";
	}
};