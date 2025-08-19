// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma warning(disable:4099)

#include "Collider2DComponent.h"
#include "Actor.h"
#include "Game.h"
#include "PhysBox2D.h"
#include "box2d.h"

/**
 * @brief 2Dコライダーコンポーネントのコンストラクタ
 */
Collider2DComponent::Collider2DComponent(Actor* owner, int updateOrder)
    : Component(owner)
    , mIsTrigger(false)
    , mIsRigidBody(false)
    , mpBody(nullptr)
{
    mOwner->GetGame()->GetPhysBox2D()->AddCollider2DComponent(this);
    mCount.clear();
}

/**
 * @brief デストラクタ
 */
Collider2DComponent::~Collider2DComponent()
{
    if (mpBody)
    {
        mOwner->GetGame()->GetPhysBox2D()->RemoveCollider2DComponent(this);
    }
    mOwner->GetGame()->GetPhysBox2D()->RemoveRigidBody2D(mpBody);

    mCount.clear();
}

/**
 * @brief 更新処理
 */
void Collider2DComponent::Update(float deltaTime)
{
    if (!mIsRigidBody) {
        auto pos = mOwner->GetPosition() + mCenter;
        auto qt = mOwner->GetRotation();
        mpBody->SetTransform(b2Vec2(pos.x * 0.01f, pos.y * 0.01f), 2.f * atan2(qt.z, qt.w));
    }

    mIsStayEx.clear();
}

/**
 * @brief 衝突オブジェクト初期化
 */
void Collider2DComponent::InitCollisionObject(const class Vector3& center, float width, float height)
{
    mCenter = center;

    b2BodyDef bodyDef;
    bodyDef.type = b2_staticBody;
    auto pos = (mOwner->GetPosition() + mCenter) * 0.01f;
    bodyDef.position.Set(pos.x, pos.y);
    bodyDef.userData.pointer = reinterpret_cast<uintptr_t>(this);

    mpBody = mOwner->GetGame()->GetPhysBox2D()->AddRigidBody2D(&bodyDef);

    b2PolygonShape shape;
    shape.SetAsBox(width * 0.01f * 0.5f, height * 0.01f * 0.5f);

    b2FixtureDef fixture;
    fixture.shape = &shape;
    fixture.density = 0.1f;
    fixture.friction = 0.3f;
    fixture.restitution = 0.5f;
    if (mIsTrigger)
        fixture.isSensor = true;

    b2Fixture* pfixture = mpBody->CreateFixture(&fixture);
}
