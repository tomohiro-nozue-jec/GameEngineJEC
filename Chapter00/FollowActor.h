// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro.Nozue
// Copyright (C) 2022 Tomohiro.Nozue. All rights reserved.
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

	virtual void ActorInput(const struct InputState& state);

	void SetVisible(bool visible);

private:

protected:
	class FollowCamera* mCameraComp;
	class SkeletalMeshComponent* mMeshComp;
	class CharacterControllerComponent* mCharaCntrlComp;
};
