// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "GameEngineJEC.h"

class BlockScriptComponent : public Component
{
public:
	// Lower update order to update first
	BlockScriptComponent(class Actor* owner, int updateOrder = 10);
	//void Update(float deltaTime) override;
	void OnCollisionEnter(const class Collision& other) override;
	void OnTriggerEnter(const class Collision& other) override;

	int mLife;

	boost::signals2::signal<void (int)> mDestroy;

};
