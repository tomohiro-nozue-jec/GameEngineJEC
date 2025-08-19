// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2025 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// -------------------------------------------------------

#include "PlayerControllerActor.h"
#include "Game.h"
#include "InputSystem.h"
#include "PawnActor.h"
#include "InputComponent.h"

#include "SphereActor.h"
#include "SphereColliderComponent.h"
#include "RigidBodyComponent.h"

/**
 * @brief プレイヤーコントローラーアクターのコンストラクタ
 */
PlayerControllerActor::PlayerControllerActor(Game* game, Actor* parent)
    : ControllerActor(game, parent)
{
}

//デストラクタ
PlayerControllerActor::~PlayerControllerActor()
{
}

void PlayerControllerActor::StartActor()
{
	ControllerActor::StartActor();

	SetUpInputComponent();
}

//更新後処理
void PlayerControllerActor::UpdateActor(float deltaTime)
{
	ControllerActor::UpdateActor(deltaTime);
}

void PlayerControllerActor::ProcessInput()
{
	ControllerActor::ProcessInput();

	if (mpControlledPawn)
	{
		mpControlledPawn->GetInputComponent()->CallAxisBinding();
		mpControlledPawn->GetInputComponent()->CallActionBinding();
	}

}

void PlayerControllerActor::Possess(PawnActor* pPawn)
{
	ControllerActor::Possess(pPawn);	
	pPawn->Possess();
}


void PlayerControllerActor::UnPossess()
{
	ControllerActor::UnPossess(); 
}
