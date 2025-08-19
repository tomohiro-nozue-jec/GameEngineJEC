// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"

/**
 * @brief 一定時間後に自身を破棄するタイマーコンポーネント
 */
class SelfKillTimerComponent : public Component
{
public:
    /**
     * @brief コンストラクタ
     * @param owner 所有アクター
     * @param updateOrder 更新順序
     */
    SelfKillTimerComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief 更新処理
     * @param deltaTime 経過時間
     */
    void Update(float deltaTime) override;

    /**
     * @brief 残り寿命タイマー
     */
    float mLifeTimer;
};
