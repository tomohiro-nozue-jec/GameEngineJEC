// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2025 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once

#include "ControllerActor.h"

/**
 * @brief プレイヤーコントローラーアクター
 */
class PlayerControllerActor : public ControllerActor
{
public:
    /**
     * @brief コンストラクタ
     * @param game Gameインスタンス
     * @param parent 親アクター
     */
    PlayerControllerActor(class Game* game, Actor* parent = nullptr);

    /**
     * @brief デストラクタ
     */
    ~PlayerControllerActor();

    void StartActor() override;

    /**
     * @brief 更新処理
     * @param deltaTime 1フレームあたりの時間経過（秒）
     */
    void UpdateActor(float deltaTime) override;

    virtual void ProcessInput() override;

    virtual void SetUpInputComponent() {}

    virtual void Possess(class PawnActor* pPawn) override;
    virtual void UnPossess() override;

protected:
};
