// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "ColliderComponent.h"

class CylinderColliderComponent : public ColliderComponent
{
public:
	CylinderColliderComponent(class Actor* owner, bool isTrigger);
	~CylinderColliderComponent();

	void SetCollisionObject(class Vector3 center, class Vector3 size) override;

private:
};
