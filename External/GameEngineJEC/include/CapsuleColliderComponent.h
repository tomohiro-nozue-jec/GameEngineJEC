// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "ColliderComponent.h"

class CapsuleColliderComponent : public ColliderComponent
{
public:
	CapsuleColliderComponent(class Actor* owner, int updateOrder = 100);
	~CapsuleColliderComponent();

	void InitCollisionObject(const class Vector3& center, float radius, float height) override;

private:
};
