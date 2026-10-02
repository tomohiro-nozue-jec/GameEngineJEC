// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "CameraComponent.h"
#include "Actor.h"
#include "Renderer.h"
#include "Game.h"
#include "AudioSystem.h"
#include "Texture.h"

/**
 * @brief カメラコンポーネントのコンストラクタ
 */
CameraComponent::CameraComponent(Actor* owner, int updateOrder)
    :SceneComponent(owner, updateOrder)
{
}

/**
 * @brief カメラコンポーネントのコンストラクタ（親コンポーネント指定）
 */
CameraComponent::CameraComponent(Actor* owner, int updateOrder, SceneComponent* parent)
    :SceneComponent(owner, updateOrder, parent)
{
}

/**
 * @brief ビュー行列を設定
 */
void CameraComponent::SetViewMatrix(const Matrix4& view)
{
    // Pass view matrix to renderer and audio system
    Game* game = mOwner->GetGame();
    game->GetRenderer()->SetViewMatrix(view);
    game->GetAudioSystem()->SetListener(view);

    auto eye = mOwner->GetPosition() + mOwner->GetForward()*128.f;
    mOwner->GetGame()->GetRenderer()->SetDepthShadowEye(eye);
}

/**
 * @brief 更新処理
 */
void CameraComponent::Update(float deltaTime)
{
}

/**
 * @brief 更新後処理
 */
void CameraComponent::UpdateAfter(float deltaTime)
{
	// ワールド変換行列からビュー行列を更新
    UpdateViewFromTransform();
}


/**
 * @brief ワールド変換行列からビュー行列を更新
 */
void CameraComponent::UpdateViewFromTransform()
{
    auto camMat = GetWorldTransform();
    Vector3 pos = camMat.GetTranslation();
    Vector3 target = Vector3::Transform(Vector3::Forward, camMat);
    Vector3 up = Vector3::UnitZ;

    Matrix4 view = Matrix4::CreateLookAt(pos, target, up);
    SetViewMatrix(view);
}