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

/**
 * @brief ポーンアクターのコンストラクタ
 */
PawnActor::PawnActor(Game* game, Actor* parent)
    : Actor(game, parent)
    , mpControllerActor(nullptr)
    , mpCharMoveComp(nullptr)
    , mbInputComponentCreated(false)
{
    mpInputComponent = new InputComponent(this);
}

/**
 * @brief デストラクタ
 */
PawnActor::~PawnActor()
{
    if (GetController())
        GetController()->UnPossess();
}

/**
 * @brief 移動入力を加える
 */
void PawnActor::AddMovementInput(const Vector3& moveInput)
{
    if (mpCharMoveComp)
    {
        mpCharMoveComp->AddInputVector(moveInput);
    }
}

/**
 * @brief 所持時の初期化
 */
void PawnActor::Possess()
{
    if (!mbInputComponentCreated) {
        SetUpPlayerInputComponent(mpControllerActor->GetPawn()->GetInputComponent());
        mbInputComponentCreated = true;
    }
}
