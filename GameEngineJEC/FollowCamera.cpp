// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "FollowCamera.h"
#include "Actor.h"

/**
 * @brief 追従カメラコンポーネントのコンストラクタ
 */
FollowCamera::FollowCamera(Actor* owner, int updateOrder)
    : CameraComponent(owner, updateOrder)
    , mHorzDist(350.0f)
    , mVertDist(250.0f)
    , mTargetDist(100.0f)
    , mSpringConstant(128.0f)
{
}

/**
 * @brief 更新後処理
 */
void FollowCamera::UpdateAfter(float deltaTime)
{
    // Compute dampening from spring constant
    float dampening = 2.0f * Math::Sqrt(mSpringConstant);
    // Compute ideal position
    Vector3 idealPos = ComputeCameraPos();
    // Compute difference between actual and ideal
    Vector3 diff = mActualPos - idealPos;
    // Compute acceleration of spring
    Vector3 acel = -mSpringConstant * diff - dampening * mVelocity;
    // Update velocity
    mVelocity += acel * deltaTime;
    // Update actual camera position
    mActualPos += mVelocity * deltaTime;
    // Target is target dist in front of owning actor
    Vector3 target = mOwner->GetPosition() + mOwner->GetForward() * mTargetDist;
    // Use actual position here, not ideal
    Matrix4 view = Matrix4::CreateLookAt(mActualPos, target, Vector3::UnitZ);
    SetViewMatrix(view);
}

/**
 * @brief 理想位置へスナップ
 */
void FollowCamera::SnapToIdeal()
{
    mActualPos = ComputeCameraPos();
    mVelocity = Vector3::Zero;
    Vector3 target = mOwner->GetPosition() + mOwner->GetForward() * mTargetDist;
    Matrix4 view = Matrix4::CreateLookAt(mActualPos, target, Vector3::UnitZ);
    SetViewMatrix(view);
}

/**
 * @brief カメラ位置計算
 */
Vector3 FollowCamera::ComputeCameraPos() const
{
    Vector3 cameraPos = mOwner->GetPosition();
    cameraPos -= mOwner->GetForward() * mHorzDist;
    cameraPos += Vector3::UnitZ * mVertDist;
    return cameraPos;
}
