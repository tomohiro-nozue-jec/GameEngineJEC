// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"

class GoalComponent : public Component
{
public:
	// Lower update order to update first
	GoalComponent(class Actor* owner, int updateOrder = 10);

	void Update(float deltaTime) override;
	void OnTriggerEnter(const class Collision& other) override;
protected:
};
