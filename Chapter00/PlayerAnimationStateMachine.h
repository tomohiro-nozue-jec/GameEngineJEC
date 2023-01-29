#pragma once
#include "GameEngineJEC.h"

class AniamtionIdle : public AnimationStateMachine
{
public:
	AniamtionIdle(class AnimationControllerComponent* owner, class Animation const* anim, class Actor const* target = nullptr)
		:AnimationStateMachine(owner, anim, target)
	{ }

	// Override with behaviors for this state
	void Update(float deltaTime) override;
	void OnEnter() override;
	void OnExit() override;

	const char* GetName() const override
	{
		return "Idle";
	}
};


class AniamtionWalk : public AnimationStateMachine
{
public:
	AniamtionWalk(class AnimationControllerComponent* owner, class Animation const* anim, class Actor const* target = nullptr)
		:AnimationStateMachine(owner, anim, target)
	{ }

	// Override with behaviors for this state
	void Update(float deltaTime) override;
	void OnEnter() override;
	void OnExit() override;

	const char* GetName() const override
	{
		return "Walk";
	}
};


class AniamtionRun : public AnimationStateMachine
{
public:
	AniamtionRun(class AnimationControllerComponent* owner, class Animation const* anim, class Actor const* target = nullptr)
		:AnimationStateMachine(owner, anim, target)
	{ }

	// Override with behaviors for this state
	void Update(float deltaTime) override;
	void OnEnter() override;
	void OnExit() override;

	const char* GetName() const override
	{
		return "Run";
	}
};


class AniamtionBack : public AnimationStateMachine
{
public:
	AniamtionBack(class AnimationControllerComponent* owner, class Animation const* anim, class Actor const* target = nullptr)
		:AnimationStateMachine(owner, anim, target)
	{ }

	// Override with behaviors for this state
	void Update(float deltaTime) override;
	void OnEnter() override;
	void OnExit() override;

	const char* GetName() const override
	{
		return "Back";
	}
};
