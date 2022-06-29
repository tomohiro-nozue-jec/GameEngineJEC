// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"
#include "Math.h"

class RigidBodyComponent : public Component
{
public:
	RigidBodyComponent(class Actor* owner);
	~RigidBodyComponent();

	void SetRigitBody();
	class btRigidBody* GetRigitBody() { return mpRigitBody; }
	void Update(float deltaTime);

private:
	class btRigidBody *mpRigitBody;
	class btDefaultMotionState* mpMyMotionState;
	Vector3 mCenter;
};
