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

/**
 * @brief カプセルアクターのコンストラクタ
 */
CapsuleActor::CapsuleActor(Game* game, Actor* parent)
    : Actor(game, parent)
{
    mSphereTopMeshComp = CreateComponent<MeshComponent>();
    mSphereTopMeshComp->SetPosition(Vector3(0.f, 0.f, 0.5f));
    mSphereTopMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_sphere.gpmesh"));

    mSphereBottomMeshComp = CreateComponent<MeshComponent>();
    mSphereBottomMeshComp->SetPosition(Vector3(0.f, 0.f, -0.5f));
    mSphereBottomMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_sphere.gpmesh"));

    mCylinderMeshComp = CreateComponent<MeshComponent>();
    mCylinderMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_cylinder.gpmesh"));

    InitObject(0.5f, 1.f);
}

/**
 * @brief カプセル形状初期化
 */
void CapsuleActor::InitObject(float radius, float height)
{
    mSphereTopMeshComp->SetScale(Vector3(radius * 2.f, radius * 2.f, radius * 2.f));
    mSphereBottomMeshComp->SetScale(Vector3(radius * 2.f, radius * 2.f, radius * 2.f));

    mSphereTopMeshComp->SetPosition(Vector3(0.f, 0.f, height / 2));
    mSphereBottomMeshComp->SetPosition(Vector3(0.f, 0.f, -height / 2));

    mCylinderMeshComp->SetScale(Vector3(radius * 2.f, radius * 2.f, height));

    mRecomputeWorldTransform = true;
}
