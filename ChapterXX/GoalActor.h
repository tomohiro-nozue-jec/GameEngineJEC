// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro.Nozue
// Copyright (C) 2022 Tomohiro.Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "GameEngineJEC.h"

class GoalActor : public Actor
{
public:
	GoalActor(class Game* game, Actor* parent = nullptr);
	void UpdateActor(float deltaTime) override;
	void OnCollisionEnter(const class Collision& other) override;

private:
	class MeshComponent* mMeshComp;
	class BoxColliderComponent* mBoxCollComp;
};
