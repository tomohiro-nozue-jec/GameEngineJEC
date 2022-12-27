// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro.Nozue
// Copyright (C) 2022 Tomohiro.Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "GameEngineJEC.h"

class PlayerActor : public FollowActor
{
public:
	PlayerActor(class Game* game,class Actor * parent= nullptr);

	void ActorInput(const struct InputState& state) override;
	void SetVisible(bool visible);
	void UpdateActor(float deltaTime) override;

	void OnCollisionEnter(const class Collision& other) override;
	void OnCollisionStay() override;
	void OnCollisionExit(const class Collision& other) override;

private:
	class AnimationControllerComponent *mAnimCtrComp;
};
