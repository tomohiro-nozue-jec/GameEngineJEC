// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "ColliderComponent.h"

class BoxColliderComponent : public ColliderComponent
{
public:
	BoxColliderComponent(class Actor* owner, bool isTrigger);
	~BoxColliderComponent();

	void SetCollisionObject(const class Vector3& center, const class Vector3& pos) override;

	void HogeUpdate();

private:
};
