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
	RigidBodyComponent(class Actor* owner);
	~RigidBodyComponent();

	void InitRigitBody(float _mass= 10.f);
	class btRigidBody* GetRigitBody();
	void Update(float deltaTime);

	void SetLinearFactor(const Vector3 &vec);
	void SetAngularFactor(const Vector3 &vec);
	void SetGravity(const Vector3& vec);

	void ApplyForce(const Vector3& force, const Vector3& pos);

	void updateAction(class btCollisionWorld* collisionWorld,  btScalar deltaTimeStep)override;
	void debugDraw(btIDebugDraw* debugDrawer) override {}

private:
	class btRigidBody* mpRigitBody;
	class btDefaultMotionState* mpMyMotionState;
	Vector3 mCenter;
};
