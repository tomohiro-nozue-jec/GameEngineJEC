// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "SphereActor.h"
#include "MeshComponent.h"
#include "Game.h"
#include "Renderer.h"
#include "Mesh.h"

/**
 * @brief 球体アクターのコンストラクタ
 */
SphereActor::SphereActor(Game* game, Actor* parent)
    : Actor(game, parent)
{
    mMeshComp = CreateComponent<MeshComponent>();
    mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_sphere.gpmesh"));
}

/**
 * @brief 球体初期化
 */
void SphereActor::InitObject(float radius)
{
    mMeshComp->SetScale(Vector3(radius * 2.f, radius * 2.f, radius * 2.f));
    mRecomputeWorldTransform = true;
}
