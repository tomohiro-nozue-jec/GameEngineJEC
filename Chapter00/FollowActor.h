// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "GameEngineJEC.h"

class FollowActor : public Actor
{
public:
	FollowActor(class Game* game);

	void ActorInput(const struct InputState& state) override;

	void SetVisible(bool visible);

	void OnCollisionEnter(const class Collision& other) override;
	void OnCollisionStay() override;
	void OnCollisionExit(const class Collision& other) override;


private:
	class FollowCamera* mCameraComp;
	class SkeletalMeshComponent* mMeshComp;
#if 0
	class MoveComponent* mMoveComp;
#else
	class CharacterControllerComponent* mCharaCntrlComp;
#endif
	bool mMoving;
};
