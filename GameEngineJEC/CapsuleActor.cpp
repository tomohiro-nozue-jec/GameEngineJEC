// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "CapsuleActor.h"
#include "MeshComponent.h"
#include "Game.h"
#include "Renderer.h"
#include "Mesh.h"

CapsuleActor::CapsuleActor(Game* game, Actor* parent)
	:Actor(game, parent)

{
	mSphereTopMeshComp = CreateComponent<MeshComponent>();
	mSphereTopMeshComp->SetPosition(Vector3(0.f, 0.f, 0.5f));
	mSphereTopMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_sphere.gpmesh"));

	mSphereBottomMeshComp = CreateComponent<MeshComponent>();
	mSphereBottomMeshComp->SetPosition(Vector3(0.f, 0.f, -0.5f));
	mSphereBottomMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_sphere.gpmesh"));

	mCylinderMeshComp = CreateComponent<MeshComponent>();
	mCylinderMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_cylinder.gpmesh"));
}

void CapsuleActor::SetScale(Vector3 scale) 
{
	mSphereTopMeshComp->SetScale(Vector3( scale.x, scale.y, scale.x));
	mSphereBottomMeshComp->SetScale(Vector3(scale.x, scale.y, scale.x));

	mSphereTopMeshComp->SetPosition(Vector3(0.f, 0.f, scale.z/2.f));
	mSphereBottomMeshComp->SetPosition(Vector3(0.f, 0.f, -scale.z /2.f));

	mCylinderMeshComp->SetScale(Vector3(scale.x, scale.y, scale.z));

	mRecomputeWorldTransform = true;
}
