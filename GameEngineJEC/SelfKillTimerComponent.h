// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"

class SelfKillTimerComponent : public Component
{
public:
	// Lower update order to update first
	SelfKillTimerComponent(class Actor* owner, int updateOrder = 10);
	void Update(float deltaTime) override;

	float mLifeTimer;

};
