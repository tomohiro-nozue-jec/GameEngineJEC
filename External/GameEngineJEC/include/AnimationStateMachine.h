#pragma once

class AnimationStateMachine
{
public:
	AnimationStateMachine(class AnimationControllerComponent* owner, class Animation const* anim, class Actor const* target = nullptr)
		:mOwner(owner)
		, mAnim(anim)
		, mTargetActor(target)
	{
	}
	// State-specific behavior
	virtual void Update(float deltaTime) = 0;
	virtual void OnEnter() = 0;
	virtual void OnExit() = 0;
	// Getter for string name of state
	virtual const char* GetName() const = 0;
protected:
	class AnimationControllerComponent* mOwner;
	class Animation const* mAnim;
	class Actor const* mTargetActor;

public:

};