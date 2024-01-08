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

RigidBody2DComponent::RigidBody2DComponent(Actor* owner, int updateOrder)
	:Component(owner)
	, mCenter(Vector3::Zero)
	, mLinearFactor(Vector3(1.f, 1.f, 1.f))
	, mAngularFactor(Vector3(1.f, 1.f, 1.f))
	, mGravity(Vector3(0, 0, -9.8f * 100.f))
	, mForce(Vector3::Zero)
	, mForcePos(Vector3::Zero)
	, mMass(10.f)
	, mLinearVelocity(Vector3::Zero)
{
	mOwner->GetGame()->GetPhysBox2D()->AddRigidBody2DComponent(this);
}

RigidBody2DComponent::~RigidBody2DComponent()
{
	mOwner->GetGame()->GetPhysBox2D()->RemoveRigidBody2DComponent(this);
}

void RigidBody2DComponent::Start()
{
	auto c2dc = this->GetOwner()->GetComponent<Collider2DComponent>();
	if (c2dc) {
		mCenter = c2dc->GetCenter();
		c2dc->GetBody()->SetType(b2_dynamicBody);
		c2dc->SetIsRigidBody(true);
	}
}

void RigidBody2DComponent::Update(float deltaTime)
{
	auto c2dc = this->GetOwner()->GetComponent<Collider2DComponent>();
	if (c2dc) {
		c2dc->GetBody()->GetPosition();
		Vector3 pos;
		pos.x= float(c2dc->GetBody()->GetPosition().x)*100.f;
		pos.y= float(c2dc->GetBody()->GetPosition().y)*100.f;
		mOwner->SetPosition(pos - mCenter);

		mOwner->SetRotation(Quaternion(Vector3::UnitZ, c2dc->GetBody()->GetAngle()));
	}
}