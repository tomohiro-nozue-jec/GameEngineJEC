// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"
#include "JecMath.h"
#include "box2d.h"

class RigidBody2DComponent : public Component
{
public:
	RigidBody2DComponent(class Actor* owner, int updateOrder = 100);
	~RigidBody2DComponent();

	void Start()override;
	void Update(float deltaTime)override;

	void SetLinearFactor(const Vector2 &vec);
	void SetAngularFactor(const Vector2 &vec);
	void SetGravity(const Vector2& vec);
	void SetMass(float mass) { mMass = mass; }

	void ApplyForce(const Vector2& force, const Vector2& pos=Vector2::Zero);
	void ApplyCentralImpulse(const Vector2& force);
	void SetLinearVelocity(const Vector2& vec);

private:
	class Collider2DComponent* mpC2dc;

	Vector3 mCenter;
	float mMass;

	Vector2 mLinearFactor;
	Vector2 mAngularFactor;
	Vector2 mGravity;
	Vector2 mForce;
	Vector2 mForcePos;
	Vector2 mLinearVelocity;
};
