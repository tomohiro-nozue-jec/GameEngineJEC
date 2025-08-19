// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "PointLightComponent.h"
#include "Shader.h"
#include "Game.h"
#include "Renderer.h"
#include "Mesh.h"
#include "VertexArray.h"
#include "Actor.h"

/**
 * @brief 点光源コンポーネントのコンストラクタ
 */
PointLightComponent::PointLightComponent(Actor* owner, int updateOrder)
    : Component(owner, updateOrder)
    , mInnerRadius(0.f)
    , mOuterRadius(0.f)
{
    owner->GetGame()->GetRenderer()->AddPointLight(this);
}

/**
 * @brief デストラクタ
 */
PointLightComponent::~PointLightComponent()
{
    mOwner->GetGame()->GetRenderer()->RemovePointLight(this);
}

/**
 * @brief 点光源描画
 */
void PointLightComponent::Draw(Shader* shader, Mesh* mesh)
{
    // ワールド変換行列をスケール・平行移動で作成
    Matrix4 scale = Matrix4::CreateScale(mOwner->GetScaleLength() * mOuterRadius / mesh->GetRadius());
    Matrix4 trans = Matrix4::CreateTranslation(mOwner->GetPosition());
    Matrix4 worldTransform = scale * trans;
    shader->SetMatrixUniform("uWorldTransform", worldTransform);

    // 点光源のシェーダ定数を設定
    shader->SetVectorUniform("uPointLight.mWorldPos", mOwner->GetPosition());
    shader->SetVectorUniform("uPointLight.mDiffuseColor", mDiffuseColor);
    shader->SetFloatUniform("uPointLight.mInnerRadius", mInnerRadius);
    shader->SetFloatUniform("uPointLight.mOuterRadius", mOuterRadius);

    // 球メッシュを描画
    glDrawElements(GL_TRIANGLES, mesh->GetVertexArray()->GetNumIndices(),
        GL_UNSIGNED_INT, nullptr);
}
