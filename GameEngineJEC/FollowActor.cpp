// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro.Nozue
// Copyright (C) 2022 Tomohiro.Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Actor.h"
#include "FollowCamera.h"
#include "MeshComponent.h"
#include "SkeletalMeshComponent.h"
#include "CharacterControllerComponent.h"
#include "FollowActor.h"

FollowActor::FollowActor(Game* game, Actor* parent)
	:Actor(game, parent)
	,mMeshComp(nullptr)
	,mCharaCtrlComp(nullptr)
{
	mCameraComp = CreateComponent<FollowCamera>();
	mCameraComp->SnapToIdeal();
}

void FollowActor::ActorInput(const struct InputState& state)
{
}

void FollowActor::SetVisible(bool visible)
{
	mMeshComp->SetVisible(visible);
}
