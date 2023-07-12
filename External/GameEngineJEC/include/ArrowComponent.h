// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "MeshComponent.h"
#include "JecMath.h"
#include <cstddef>

class ArrowComponent : public MeshComponent
{
public:
	ArrowComponent(class Actor* owner, int updateOrder = 100, SceneComponent* parent = nullptr);
	~ArrowComponent() {};

	void Start() override;

protected:
};
