// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma warning(disable:4099)

#include "RigidBody2DComponent.h"
#include "Collider2DComponent.h"
#include "Actor.h"
#include "Game.h"
#include "PhysBox2D.h"

/**
 * @brief 2Dリジッドボディコンポーネントのコンストラクタ
 */
RigidBody2DComponent::RigidBody2DComponent(Actor* owner, int updateOrder)
    : Component(owner)
    , mCenter(Vector3::Zero)
    , mLinearFactor(Vector2(1.f, 1.f))
    , mAngularFactor(Vector2(1.f, 1.f))
    , mGravity(Vector2(0, -9.8f))
    , mForce(Vector2::Zero)
    , mForcePos(Vector2::Zero)
    , mMass(10.f)
    , mLinearVelocity(Vector2::Zero)
    , mpC2dc(nullptr)
{
    mOwner->GetGame()->GetPhysBox2D()->AddRigidBody2DComponent(this);
}

/**
 * @brief デストラクタ
 */
RigidBody2DComponent::~RigidBody2DComponent()
{
    mOwner->GetGame()->GetPhysBox2D()->RemoveRigidBody2DComponent(this);
}

/**
 * @brief 初期化処理
 */
void RigidBody2DComponent::Start()
{
    mpC2dc = this->GetOwner()->GetComponent<Collider2DComponent>();
    if (mpC2dc) {
        mCenter = mpC2dc->GetCenter();
        mpC2dc->GetBody()->SetType(b2_dynamicBody);
        mpC2dc->SetIsRigidBody(true);
    }
}

/**
 * @brief 更新処理
 */
void RigidBody2DComponent::Update(float deltaTime)
{
    if (mpC2dc) {
        auto body = mpC2dc->GetBody();
        auto gravity = b2Vec2(mGravity.x, mGravity.y) - body->GetWorld()->GetGravity();
        body->ApplyForce(body->GetMass() * gravity, mpC2dc->GetBody()->GetWorldCenter(), true);

        mpC2dc->GetBody()->GetPosition();
        Vector3 pos;
        pos.x = float(mpC2dc->GetBody()->GetPosition().x) * 100.f;
        pos.y = float(mpC2dc->GetBody()->GetPosition().y) * 100.f;
        mOwner->SetPosition(pos - mCenter);

        mOwner->SetRotation(Quaternion(Vector3::UnitZ, mpC2dc->GetBody()->GetAngle()));
    }
}

/**
 * @brief 重力設定
 */
void RigidBody2DComponent::SetGravity(const Vector2& vec)
{
    mGravity = vec;
}

/**
 * @brief 線形速度設定
 */
void RigidBody2DComponent::SetLinearVelocity(const Vector2& vec)
{
    mpC2dc->GetBody()->SetLinearVelocity(b2Vec2(vec.x, vec.y));
}