// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

class StateMachine
{
public:
	StateMachine(class Actor const* target = nullptr)
		:mTargetActor(target)
	{
	}

	virtual ~StateMachine() {};

	// State-specific behavior
	virtual void Update(float deltaTime) = 0;
	virtual void OnEnter() = 0;
	virtual void OnExit() = 0;
	// Getter for string name of state
	virtual const char* GetName() const = 0;
protected:
	class Actor const* mTargetActor;

public:

};

class AnimationStateMachine : public StateMachine
{
public:
	AnimationStateMachine(class AnimationControllerComponent* owner, class Animation const* anim, class Actor const* target = nullptr)
		:StateMachine(target)
		,mOwner(owner)
		,mAnim(anim)
	{
	}
protected:
	class AnimationControllerComponent* mOwner;
	class Animation const* mAnim;
};


class AIStateMachine : public StateMachine
{
public:
	AIStateMachine(class AIControllerComponent* owner, class Actor const* target = nullptr)
		:StateMachine(target)
		, mOwner(owner)
	{
	}
protected:
	class AIControllerComponent* mOwner;
};