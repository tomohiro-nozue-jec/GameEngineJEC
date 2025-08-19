// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Actor.h"
#include "AmplitudeComponent.h"

/**
 * @brief 振幅コンポーネントのコンストラクタ
 */
AmplitudeComponent::AmplitudeComponent(class Actor* owner, int updateOrder)
    : Component(owner, updateOrder)
    , mFrequency(1)
    , mAmplitude(Vector3(0, 100, 0))
    , mTimer(0.f)
{
    mPos = mOwner->GetPosition();
}

/**
 * @brief 更新処理
 */
void AmplitudeComponent::Update(float deltaTime)
{
    auto qt = mOwner->GetRotation();
    auto ampitude = Vector3::Transform(mAmplitude, qt);

    auto pos = mPos + ampitude * Math::Sin(Math::ToRadians(mTimer * (360.f * mFrequency)));
    mOwner->SetPosition(pos);

    mTimer += deltaTime;
}
