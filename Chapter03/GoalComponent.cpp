// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "GameEngineJec.h"
#include "GoalComponent.h"
#include "PrintString.h"
#include "GameScene.h"

GoalComponent::GoalComponent(class Actor* owner, int updateOrder)
	:Component(owner, updateOrder)
{
}

void GoalComponent::Update(float deltaTime)
{
	Component::Update(deltaTime);
}

void GoalComponent::OnTriggerEnter(const class Collision& other)
{
}