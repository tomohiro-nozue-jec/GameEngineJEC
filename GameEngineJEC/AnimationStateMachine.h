#pragma once

class AnimationStateMachine
{
public:
	AnimationStateMachine(class AnimationControllerComponent* owner, class Actor const * target= nullptr)
		:mOwner(owner)
		, mTargetActor(target)
	{ }
	// State-specific behavior
	virtual void Update(float deltaTime) = 0;
	virtual void OnEnter() = 0;
	virtual void OnExit() = 0;
	// Getter for string name of state
	virtual const char* GetName() const = 0;
protected:
	class AnimationControllerComponent* mOwner;
	class Actor const* mTargetActor;

public:

};

class AniamtionWalk : public AnimationStateMachine
{
public:
	AniamtionWalk(class AnimationControllerComponent* owner, class Actor const* target = nullptr)
		:AnimationStateMachine(owner, target)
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
	AniamtionRun(class AnimationControllerComponent* owner, class Actor const* target = nullptr)
		:AnimationStateMachine(owner, target)
	{ }

	// Override with behaviors for this state
	void Update(float deltaTime) override;
	void OnEnter() override;
	void OnExit() override;

	const char* GetName() const override
	{ return "Run"; }
};