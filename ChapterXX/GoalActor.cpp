// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro.Nozue
// Copyright (C) 2022 Tomohiro.Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "GameEngineJEC.h"
#include "GoalActor.h"
#include "BulletCollision\CollisionDispatch\btGhostObject.h"


GoalActor::GoalActor(Game* game, Actor* parent)
	:Actor(game, parent)
{
	SetName("GOAL");

	mMeshComp = new MeshComponent(this);
	mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_cube.gpmesh"));

	SetPosition(Vector3(1400.f, 0.f, 300.f));
	SetScale(Vector3(300.0f, 300.0f, 40.0f));

	mBoxCollComp = new BoxColliderComponent(this, false);
	mBoxCollComp->InitCollisionObject(Vector3::Zero, GetScale() * 0.5f);
}

void GoalActor::UpdateActor(float deltaTime)
{
	Actor::UpdateActor(deltaTime);
}


void GoalActor::OnCollisionEnter(const Collision& other)
{
	Actor::OnCollisionEnter(other);

	printf("GoalActor::OnCollisionEnter()\n");
}