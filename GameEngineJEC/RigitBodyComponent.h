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
#include "BulletDynamics\Dynamics\btActionInterface.h"

class RigidBodyComponent : public Component, public btActionInterface
{
public:
	RigidBodyComponent(class Actor* owner, int updateOrder = 100);
	~RigidBodyComponent();

	class btRigidBody* GetRigitBody();
	void Start()override;
	void Update(float deltaTime)override;

	void SetLinearFactor(const Vector3 &vec);
	void SetAngularFactor(const Vector3 &vec);
	void SetGravity(const Vector3& vec);
	void SetMass(float mass) { mMass = mass; }

	void ApplyForce(const Vector3& force, const Vector3& pos=Vector3::Zero);
	void ApplyCentralImpulse(const Vector3& force);
	void SetLinearVelocity(const Vector3& vec);

	void updateAction(class btCollisionWorld* collisionWorld,  btScalar deltaTimeStep)override;
	void debugDraw(btIDebugDraw* debugDrawer) override {}

private:
	class btRigidBody* mpRigitBody;
	class btDefaultMotionState* mpMyMotionState;
	Vector3 mCenter;
	float mMass;

	Vector3 mLinearFactor;
	Vector3 mAngularFactor;
	Vector3 mGravity;
	Vector3 mForce;
	Vector3 mForcePos;
	Vector3 mLinearVelocity;
};
