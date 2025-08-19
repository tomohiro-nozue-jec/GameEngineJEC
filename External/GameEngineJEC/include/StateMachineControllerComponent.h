// ----------------------------------------------------------------
// From Game Programming in C++ by Tomohiro Nozue
// Copyright (C) 2022 Tomohiro Nozue. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#pragma once
#include "Component.h"
#include "JecMath.h"
#include <cstddef>
#include <unordered_map>
#include <string>
#include <any>

/**
 * @brief ステートマシン制御コンポーネント
 */
class StateMachineControllerComponent : public Component
{
public:
    /**
     * @brief コンストラクタ
     * @param owner アクター
     * @param updateOrder 更新順序
     */
    StateMachineControllerComponent(Actor* owner, int updateOrder = 100);

    /**
     * @brief デストラクタ
     */
    virtual ~StateMachineControllerComponent();

    /**
     * @brief 初期化処理
     */
    void Start()  override;

    /**
     * @brief 更新処理
     * @param deltaTime 経過時間
     */
    void Update(float deltaTime) override;

    /**
     * @brief ステート変更
     * @param name ステート名
     * @return ステート変更結果
     */
    int ChangeState(const std::string& name);

    /**
     * @brief ステート登録
     * @param state ステート
     */
    void RegisterState(class StateMachine* state);

    /**
     * @brief ブラックボード
     */
    std::unordered_map<std::string, std::any> mBlackBoard;

    /**
     * @brief ブラックボード値設定
     * @param name パラメータ名
     * @param param 値
     */
    template<class InBB>
    void SetParam(const std::string& name, InBB param) { mBlackBoard[name] = param; }

    /**
     * @brief ブラックボード値取得
     * @param name パラメータ名
     * @return 値
     */
    template<class OutBB>
    OutBB GetParam(const std::string& name) { return any_cast<OutBB>(mBlackBoard[name]); }

protected:
    /**
     * @brief ステート名→ステートマシンマップ
     */
    std::unordered_map<std::string, class StateMachine*> mStateMap;

    /**
     * @brief 現在のステート
     */
    class StateMachine* mCurrentState;

    /**
     * @brief Start前のChangeState用
     */
    std::string mChangeStateNameAtStart;
};
