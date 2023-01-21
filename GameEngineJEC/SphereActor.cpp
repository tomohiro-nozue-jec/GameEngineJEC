// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "SphereActor.h"
#include "MeshComponent.h"
#include "Game.h"
#include "Renderer.h"
#include "Mesh.h"

SphereActor::SphereActor(Game* game, Actor* parent)
	:Actor(game, parent)
{
	mMeshComp = CreateComponent<MeshComponent>();
	mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_sphere.gpmesh"));
}