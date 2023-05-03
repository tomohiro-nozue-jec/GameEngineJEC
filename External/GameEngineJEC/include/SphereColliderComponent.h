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
	SphereColliderComponent(class Actor* owner, int updateOrder = 100);
	~SphereColliderComponent();

	void InitCollisionObject(const class Vector3& center, float radius) override;

private:
};
