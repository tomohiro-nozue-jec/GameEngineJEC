// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "CubeActor.h"
#include "SkeletalMeshComponent.h"
#include "Game.h"
#include "Renderer.h"
#include "Mesh.h"

/**
 * @brief 立方体アクターのコンストラクタ
 */
CubeActor::CubeActor(Game* game, Actor* parent)
    : Actor(game, parent)
{
    mMeshComp = CreateComponent<MeshComponent>();
    mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_cube.gpmesh"));
}

/**
 * @brief 立方体初期化
 */
void CubeActor::InitObject(float x, float y, float z)
{
    mMeshComp->SetScale(Vector3(x, y, z));
    mRecomputeWorldTransform = true;
}
