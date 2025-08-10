// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2025 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

/**
* @file PlayerControllerActor.h
* @brief プレイヤーコントローラーアクター
* @author Tomohiro Nozue
*/

#pragma once

#include "ControllerActor.h"

class PlayerControllerActor : public ControllerActor
{
public:
	/**
	* コンストラクタ
	*
	* @param[out] game Gameインスタンスのポインタ
	*/
	PlayerControllerActor(class Game* game, Actor* parent = nullptr);

	/**
	* デストラクタ
	*
	*/
	~PlayerControllerActor();

	void StartActor() override;

	/**
	* 更新処理
	* @param[out] deltaTime 1フレームあたりの時間経過（秒）
	*
	*/
	void UpdateActor(float deltaTime) override;

	virtual void ProcessInput() override;

	virtual void SetUpInputComponent() {}

	virtual void Possess(class PawnActor* pPawn) override;
	virtual void UnPossess() override;

protected:
};
