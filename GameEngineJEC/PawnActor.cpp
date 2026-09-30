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
	// コントローラーがポーンを所持している場合、所持解除を行う
    if (GetController())
        GetController()->UnPossess();
}

/**
 * @brief 移動入力を加える
 */
void PawnActor::AddMovementInput(const Vector3& moveInput)
{
	// キャラクター移動コンポーネントが存在する場合、入力ベクトルを加算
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
	// コントローラーがポーンを所持した際に、入力コンポーネントのセットアップを行う
    if (!mbInputComponentCreated) {
		// 入力コンポーネントのセットアップを行う
        SetUpPlayerInputComponent(mpInputComponent);
        mbInputComponentCreated = true;
    }
}
