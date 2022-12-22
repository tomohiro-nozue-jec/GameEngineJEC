// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "GameEngineJEC.h"

class BarActor : public Actor
{
public:
	BarActor(class Game* game, Actor* parent = nullptr);
	void ActorInput(const struct InputState& state) override;
	void OnCollisionEnter(const class Collision& other) override;
	void OnCollisionStay() override;
	void OnCollisionExit(const class Collision& other) override;
	void UpdatePreActor(float deltaTime) override;
	void UpdateActor(float deltaTime) override;

private:
	class MoveComponent* mMoveComp;
};
