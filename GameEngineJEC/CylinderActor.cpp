// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "CylinderActor.h"
#include "MeshComponent.h"
#include "Game.h"
#include "Renderer.h"
#include "Mesh.h"

/**
 * @brief 円柱アクターのコンストラクタ
 */
CylinderActor::CylinderActor(Game* game, Actor* parent)
    : Actor(game, parent)
{
    mMeshComp = CreateComponent<MeshComponent>();
    mMeshComp->SetMesh(game->GetRenderer()->GetMesh("Assets/3dpg_cylinder.gpmesh"));
}

/**
 * @brief 円柱初期化
 */
void CylinderActor::InitObject(float radius, float height)
{
    mMeshComp->SetScale(Vector3(radius * 2.f, radius * 2.f, height));
    mRecomputeWorldTransform = true;
}