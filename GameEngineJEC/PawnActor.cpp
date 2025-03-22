// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2025 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// -------------------------------------------------------

#include "PawnActor.h"
#include "ControllerActor.h"
#include "InputComponent.h"

//コンストラクタ
PawnActor::PawnActor(Game* game, Actor* parent)
	:Actor(game, parent)
	, mpControllerActor(nullptr)
	, mpCharMoveComp(nullptr)
{
}

//デストラクタ
PawnActor::~PawnActor()
{
}

void PawnActor::AddMovementInput(const Vector3& moveInput)
{
	if (mpCharMoveComp)
	{
		mpCharMoveComp->AddInputVector(moveInput);
	}
}
