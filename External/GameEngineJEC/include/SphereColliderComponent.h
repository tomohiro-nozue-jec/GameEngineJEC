// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "ColliderComponent.h"

class SphereColliderComponent : public ColliderComponent
{
public:
	SphereColliderComponent(class Actor* owner, bool isTrigger);
	~SphereColliderComponent();

	void SetCollisionObject(const class Vector3& center, float radius) override;

private:
};
