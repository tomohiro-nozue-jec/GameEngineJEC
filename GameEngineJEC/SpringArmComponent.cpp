// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "SpringArmComponent.h"
#include "Actor.h"
#include "Game.h"
#include "PhysWorldEx.h"

/**
 * @brief コンストラクタ
 *        アームの先端（カメラの設置点）を表す子コンポーネントをここで生成しておく
 */
SpringArmComponent::SpringArmComponent(Actor* owner, int updateOrder)
    : SceneComponent(owner, updateOrder)
{
    // アーム先端は自身(SpringArmComponent)を親とする子コンポーネントとして生成
    mArmEndComponent = new SceneComponent(owner, updateOrder + 1, this);
}

/**
 * @brief 更新後処理
 *        自身(ソケット)のワールド変換はSceneComponentの通常の仕組み(ComputeWorldTransform)で
 *        已に計算済みであるため、ここではアーム先端コンポーネントの位置のみを計算する。
 */
void SpringArmComponent::UpdateAfter(float deltaTime)
{
    // アームの根本(ソケット)のワールド位置・向きは、自身のワールド変換そのもの
    const Matrix4& socketWorld = GetWorldTransform();
    Vector3 pivot = socketWorld.GetTranslation();
    Vector3 armForward = Vector3::Transform(Vector3::Forward, socketWorld) - pivot;
    armForward.Normalize();

    // 衝突を考慮しない理想のアーム先端位置（ワールド座標）
    Vector3 desiredPos = ComputeDesiredArmEndPos(pivot, armForward);

    // Bulletによる衝突判定を行い、めり込みを防止した位置に補正
    Vector3 targetPos = mCollisionEnabled ? ResolveCollision(pivot, desiredPos) : desiredPos;

    // 初回は目標位置へスナップ（初期振動防止）
    if (!mHasValidActualPos) {
        mActualPos = targetPos;
        mVelocity = Vector3::Zero;
        mHasValidActualPos = true;
    }
    else {
        // バネによる減衰を軸別に適用（X/Yを速く、Zは穏やかに）
        Vector3 diff = mActualPos - targetPos;

        float dampXY = 2.0f * Math::Sqrt(mSpringConstantHorizontal);
        float dampZ = 2.0f * Math::Sqrt(mSpringConstantVertical);

        Vector3 acel;
        acel.x = -mSpringConstantHorizontal * diff.x - dampXY * mVelocity.x;
        acel.y = -mSpringConstantHorizontal * diff.y - dampXY * mVelocity.y;
        acel.z = -mSpringConstantVertical * diff.z - dampZ * mVelocity.z;

        mVelocity += acel * deltaTime;
        mActualPos += mVelocity * deltaTime;
    }

    // ワールド座標で計算したアーム先端位置を、アーム先端コンポーネントの親(=自身)からの
    // 相対座標に変換して設定する
    Vector3 localPos = Vector3::Transform(mActualPos, Matrix4::CreateInverse(socketWorld));
    mArmEndComponent->SetPosition(localPos);

    // このフレーム内でCameraComponentが正しいワールド行列を読めるように即時再計算
    mArmEndComponent->ComputeWorldTransform(true);
}

/**
 * @brief アームの理想位置（衝突考慮前）を計算
 */
Vector3 SpringArmComponent::ComputeDesiredArmEndPos(const Vector3& pivot, const Vector3& armForward) const
{
    // アームはソケットの前方ではなく、後方（-armForward方向）に伸びる（UE5のSpringArmと同じ）
    return pivot - armForward * mArmLength;
}

/**
 * @brief Bulletでレイキャストし、衝突がある場合はアーム長を縮める
 */
Vector3 SpringArmComponent::ResolveCollision(const Vector3& pivot, const Vector3& desiredPos) const
{
    auto physWorld = mOwner->GetGame()->GetPhysWorldEx();
    if (!physWorld) {
        return desiredPos;
    }

    PhysWorldEx::RayHitResults results;
    physWorld->RayTest(pivot, desiredPos, results);

    if (results.mHitFractions.empty()) {
        return desiredPos;
    }

    int nearestIndex = 0;
    for (size_t i = 1; i < results.mHitFractions.size(); ++i) {
        if (results.mHitFractions[i] < results.mHitFractions[nearestIndex]) {
            nearestIndex = static_cast<int>(i);
        }
    }

    Vector3 hitPoint = results.mHitPoints[nearestIndex];
    Vector3 dirToPivot = pivot - hitPoint;
    dirToPivot.Normalize();

    return hitPoint + dirToPivot * mCollisionMargin;
}