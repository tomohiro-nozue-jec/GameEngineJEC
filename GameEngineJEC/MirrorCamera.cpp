// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "MirrorCamera.h"
#include "Actor.h"
#include "Game.h"
#include "Renderer.h"

/**
 * @brief ミラーカメラコンポーネントのコンストラクタ
 */
MirrorCamera::MirrorCamera(Actor* owner, int updateOrder)
    : CameraComponent(owner, updateOrder)
    , mHorzDist(150.0f)
    , mVertDist(200.0f)
    , mTargetDist(400.0f)
{
}

/**
 * @brief 更新後処理
 */
void MirrorCamera::UpdateAfter(float deltaTime)
{
    Vector3 idealPos = ComputeCameraPos();
    Vector3 target = mOwner->GetPosition() - mOwner->GetForward() * mTargetDist;
    Matrix4 view = Matrix4::CreateLookAt(idealPos, target, Vector3::UnitZ);
    Game* game = mOwner->GetGame();
    game->GetRenderer()->SetMirrorView(view);
}

/**
 * @brief 理想位置へスナップ
 */
void MirrorCamera::SnapToIdeal()
{
    Vector3 idealPos = ComputeCameraPos();
    Vector3 target = mOwner->GetPosition() - mOwner->GetForward() * mTargetDist;
    Matrix4 view = Matrix4::CreateLookAt(idealPos, target, Vector3::UnitZ);
    Game* game = mOwner->GetGame();
    game->GetRenderer()->SetMirrorView(view);
}

/**
 * @brief カメラ位置計算
 */
Vector3 MirrorCamera::ComputeCameraPos() const
{
    Vector3 cameraPos = mOwner->GetPosition();
    cameraPos += mOwner->GetForward() * mHorzDist;
    cameraPos += Vector3::UnitZ * mVertDist;
    return cameraPos;
}
