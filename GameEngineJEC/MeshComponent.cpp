// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "MeshComponent.h"
#include "Shader.h"
#include "Mesh.h"
#include "Actor.h"
#include "Game.h"
#include "Renderer.h"
#include "Texture.h"
#include "VertexArray.h"

/**
 * @brief メッシュコンポーネントのコンストラクタ
 */
MeshComponent::MeshComponent(Actor* owner, int updateOrder, SceneComponent* parent)
    : SceneComponent(owner, updateOrder, parent)
    , mMesh(nullptr)
    , mTextureIndex(0)
    , mVisible(true)
    , mIsSkeletal(false)
{
}

/**
 * @brief デストラクタ
 */
MeshComponent::~MeshComponent()
{
    mOwner->GetGame()->GetRenderer()->RemoveMeshComp(this);
}

/**
 * @brief 初期化処理
 */
void MeshComponent::Start()
{
    mOwner->GetGame()->GetRenderer()->AddMeshComp(this);
}

/**
 * @brief メッシュ設定
 */
void MeshComponent::SetMesh(class Mesh* mesh)
{
    mMesh = mesh;
}

/**
 * @brief メッシュ描画
 */
void MeshComponent::Draw(Shader* shader)
{
    if (mMesh)
    {
        shader->SetMatrixUniform("uWorldTransform", mWorldTransform);
        shader->SetFloatUniform("uSpecPower", mMesh->GetSpecPower());
        Texture* t = mMesh->GetTexture(mTextureIndex);
        if (t)
        {
            t->SetActive();
        }
        VertexArray* va = mMesh->GetVertexArray();
        va->SetActive();
        glDrawElements(GL_TRIANGLES, va->GetNumIndices(), GL_UNSIGNED_INT, nullptr);
    }
}
