// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "StateMachineControllerComponent.h"

/**
 * @brief AI制御用コンポーネント
 */
class AIControllerComponent : public StateMachineControllerComponent
{
public:
    /**
     * @brief コンストラクタ
     * @param owner アクターインスタンスのポインタ
     * @param updateOrder 更新処理の優先順位
     */
    AIControllerComponent(class Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    virtual ~AIControllerComponent();

    /**
     * @brief 状態マシンを生成
     * @tparam TStateMachine 状態マシンクラス
     */
    template<class TStateMachine>
    void CreateStateMachine()
    {
        this->RegisterState(new TStateMachine(this));
    }

protected:
    // メンバ変数なし
};
