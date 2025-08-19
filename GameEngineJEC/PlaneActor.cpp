// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "PlaneActor.h"
#include "MeshComponent.h"
#include "Game.h"
#include "Renderer.h"
#include "Mesh.h"

/**
 * @brief 平面アクターのコンストラクタ
 */
PlaneActor::PlaneActor(Game* game, Actor* parent)
    : Actor(game, parent)
{
    mMeshComp = CreateComponent<MeshComponent>();
    mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_plane.gpmesh"));
}

/**
 * @brief 平面初期化
 */
void PlaneActor::InitObject(float x, float y)
{
    mMeshComp->SetScale(Vector3(x, y, 1.f));
    mRecomputeWorldTransform = true;
}
