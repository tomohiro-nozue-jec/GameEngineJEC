// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "ColliderComponent.h"

class PlaneColliderComponent : public ColliderComponent
{
public:
	PlaneColliderComponent(class Actor* owner, int updateOrder = 100);
	~PlaneColliderComponent();

	void InitCollisionObject(const class Vector3& center, const class Vector2& size) override;

private:
};
