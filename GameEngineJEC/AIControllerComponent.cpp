// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include "Actor.h"
#include "StateMachine.h"
#include "AIControllerComponent.h"

//コンストラクタ
AIControllerComponent::AIControllerComponent(Actor* owner, int updateOrder)
	:StateMachineControllerComponent(owner, updateOrder)
{
}

//デストラクタ
AIControllerComponent::~AIControllerComponent()
{
}
