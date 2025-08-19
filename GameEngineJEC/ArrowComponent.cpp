// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "ArrowComponent.h"
#include "Shader.h"
#include "Mesh.h"
#include "Actor.h"
#include "Game.h"
#include "Renderer.h"
#include "Texture.h"
#include "VertexArray.h"

/**
 * @brief 矢印コンポーネントのコンストラクタ
 */
ArrowComponent::ArrowComponent(Actor* owner, int updateOrder, SceneComponent* parent)
    : MeshComponent(owner, updateOrder, parent)
{
}

/**
 * @brief 初期化処理
 */
void ArrowComponent::Start()
{
    MeshComponent::Start();
    SetMesh(mOwner->GetGame()->GetRenderer()->GetMesh("Assets/xyz_arrow_100.gpmesh"));
}
