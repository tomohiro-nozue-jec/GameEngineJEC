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
    , mpTargetLookActor(nullptr)
{
}

/**
 * @brief 注視対象アクターを設定
 */
void CameraComponent::SetTargetLookActor(const Actor *pTarget, const Vector3& up)
{
    mpTargetLookActor = pTarget;

    ClearManualView();
}

/**
 * @brief 指定位置からターゲットを注視
 */
void CameraComponent::SetLookAt(const Vector3& pos, const Vector3& target, const Vector3& up)
{
	mIsManualView = true;  //手動ビュー設定モードにする

    Matrix4 view = Matrix4::CreateLookAt(pos, target, up);  //ビュー行列を作成
    SetViewMatrix(view);                                    //ビュー行列を設定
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
    if(mIsManualView)
		return;  //手動ビュー設定モードの場合は自動更新しない

    auto camMat = GetWorldTransform();
    Vector3 pos = camMat.GetTranslation();
    Vector3 target;
    Vector3 up = Vector3::UnitZ;

	// 注視対象アクターが設定されている場合はその位置をターゲットにする
    if (mpTargetLookActor) {
        target = mpTargetLookActor->GetPosition();
    }
	// 設定されていない場合はカメラの前方方向をターゲットにする
    else {
        target = Vector3::Transform(Vector3::Forward, camMat);
    }

    Matrix4 view = Matrix4::CreateLookAt(pos, target, up);  //ビュー行列を作成
    SetViewMatrix(view);                                    //ビュー行列を設定
}
