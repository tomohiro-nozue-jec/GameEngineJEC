// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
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
	SelfKillTimerComponent(class Actor* owner, int updateOrder = 100);
	void Update(float deltaTime) override;

	float mLifeTimer;

};
