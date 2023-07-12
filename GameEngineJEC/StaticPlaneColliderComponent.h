// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "ColliderComponent.h"

class StaticPlaneColliderComponent : public ColliderComponent
{
public:
	StaticPlaneColliderComponent(class Actor* owner, int updateOrder = 100);
	~StaticPlaneColliderComponent();

	void InitCollisionObject(const class Vector3& center, const class Vector3& normal, float constant) override;

private:
};
